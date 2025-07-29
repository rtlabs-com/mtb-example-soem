/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>

#include "osal.h"
#include "soem/soem.h"

#include "rte_shell.h"
#include "utils.h"

#define EC_TIMEOUTMON 500

#define NSEC_PER_SEC  1000000000

static uint8 * IOmap = NULL;
static os_thread_t * threadrt;
static os_thread_t * thread1;
static int expectedWKC;
static int wkc;
static int mappingdone, dorun, inOP, dowkccheck;
static int currentgroup = 0;
static int cycle = 0;
static int64_t cycletime = 1000000;

static ecx_contextt *ctx = NULL;

void ecatbringup(char *ifname);

/* add ns to ec_timet */
void add_time_ns(ec_timet *ts, int64 addtime)
{
   ec_timet addts;

   addts.tv_nsec = addtime % NSEC_PER_SEC;
   addts.tv_sec = (addtime - addts.tv_nsec) / NSEC_PER_SEC;
   osal_timespecadd(ts, &addts, ts);
}

static float pgain = 0.01f;
static float igain = 0.00002f;
/* set sync point 500us later than DC sync, just as example */
static int64 syncoffset = 500000;
static int64 timeerror;

/* PI calculation to get linux time synced to DC time */
void ec_sync(int64 reftime, int64 cycletime, int64 *offsettime)
{
   static int64 integral = 0;
   int64 delta;
   delta = (reftime - syncoffset) % cycletime;
   if (delta > (cycletime / 2))
   {
      delta = delta - cycletime;
   }
   timeerror = -delta;
   integral += timeerror;
   *offsettime = (int64)((timeerror * pgain) + (integral * igain));
}

/* Cyclic RT EtherCAT thread */
void ecatthread(void * arg)
{
   ec_timet ts;
   int ht;
   static int64_t toff = 0;

   dorun = 0;
   while (!mappingdone)
   {
      os_tick_sleep(1000);
   }
   osal_get_monotonic_time(&ts);
   ht = (ts.tv_nsec / 1000000) + 1; /* round to nearest ms */
   ts.tv_nsec = ht * 1000000;
   ecx_send_processdata(ctx);
   while (1)
   {
      /* calculate next cycle start */
      add_time_ns(&ts, cycletime + toff);
      /* wait to cycle start */
      osal_monotonic_sleep(&ts);
      if (dorun > 0)
      {
         cycle++;
         wkc = ecx_receive_processdata(ctx, EC_TIMEOUTRET);
         if (wkc != expectedWKC)
            dowkccheck++;
         else
            dowkccheck = 0;

         if (ctx->slavelist[0].hasdc && (wkc > 0))
         {
            /* calculate toff to get time and DC synced */
            ec_sync(ctx->DCtime, cycletime, &toff);
         }
         ecx_mbxhandler(ctx, 0, 4);
         ecx_send_processdata(ctx);
      }
   }
}

/* Slave error handler */
void ecatcheck(void *arg)
{
   int slaveix;
   char *iface = (char *)arg;

   /* bringup network */
   ecatbringup(iface);

   while (1)
   {
      if (inOP && ((dowkccheck > 2) || ctx->grouplist[currentgroup].docheckstate))
      {
         /* one or more slaves are not responding */
         ctx->grouplist[currentgroup].docheckstate = FALSE;
         ecx_readstate(ctx);
         for (slaveix = 1; slaveix <= ctx->slavecount; slaveix++)
         {
            ec_slavet *slave = &ctx->slavelist[slaveix];

            if ((slave->group == currentgroup) && (slave->state != EC_STATE_OPERATIONAL))
            {
               ctx->grouplist[currentgroup].docheckstate = TRUE;
               if (slave->state == (EC_STATE_SAFE_OP + EC_STATE_ERROR))
               {
                  printf("ERROR : slave %d is in SAFE_OP + ERROR, attempting ack.\n", slaveix);
                  slave->state = (EC_STATE_SAFE_OP + EC_STATE_ACK);
                  ecx_writestate(ctx, slaveix);
               }
               else if (slave->state == EC_STATE_SAFE_OP)
               {
                  printf("WARNING : slave %d is in SAFE_OP, change to OPERATIONAL.\n", slaveix);
                  slave->state = EC_STATE_OPERATIONAL;
                  if (slave->mbxhandlerstate == ECT_MBXH_LOST) slave->mbxhandlerstate = ECT_MBXH_CYCLIC;
                  ecx_writestate(ctx, slaveix);
               }
               else if (slave->state > EC_STATE_NONE)
               {
                  if (ecx_reconfig_slave(ctx, slaveix, EC_TIMEOUTMON) >= EC_STATE_PRE_OP)
                  {
                     slave->islost = FALSE;
                     printf("MESSAGE : slave %d reconfigured\n", slaveix);
                  }
               }
               else if (!slave->islost)
               {
                  /* re-check state */
                  ecx_statecheck(ctx, slaveix, EC_STATE_OPERATIONAL, EC_TIMEOUTRET);
                  if (slave->state == EC_STATE_NONE)
                  {
                     slave->islost = TRUE;
                     slave->mbxhandlerstate = ECT_MBXH_LOST;
                     /* zero input data for this slave */
                     if (slave->Ibytes)
                     {
                        memset(slave->inputs, 0x00, slave->Ibytes);
                     }
                     printf("ERROR : slave %d lost\n", slaveix);
                  }
               }
            }
            if (slave->islost)
            {
               if (slave->state <= EC_STATE_INIT)
               {
                  if (ecx_recover_slave(ctx, slaveix, EC_TIMEOUTMON))
                  {
                     slave->islost = FALSE;
                     printf("MESSAGE : slave %d recovered\n", slaveix);
                  }
               }
               else
               {
                  slave->islost = FALSE;
                  printf("MESSAGE : slave %d found\n", slaveix);
               }
            }
         }
         if (!ctx->grouplist[currentgroup].docheckstate)
            printf("OK : all slaves resumed OPERATIONAL.\n");
         dowkccheck = 0;
      }
      os_tick_sleep(10);
   }
}

/* Transition network to operational state */
void ecatbringup(char *ifname)
{
   printf("EtherCAT Startup\n");

   IOmap = os_malloc(4096);
   if (!IOmap)
   {
      printf("Failed to allocate IOmap\n");
      return;
   }

   // Dynamically allocate memory for ctx
   ctx = (ecx_contextt *)os_malloc(sizeof(ecx_contextt));
   if (!ctx)
   {
      printf("Failed to allocate memory for ctx\n");
      os_free(IOmap);
      return;
   }

   memset(ctx, 0, sizeof(ecx_contextt)); // Initialize memory

   int rv = ecx_init(ctx, ifname);
   if (rv)
   {
      ecx_config_init(ctx);
      if (ctx->slavecount > 0)
      {
         ec_groupt *group = &ctx->grouplist[0];

         ecx_config_map_group(ctx, IOmap, 0);
         expectedWKC = (group->outputsWKC * 2) + group->inputsWKC;
         printf("%d slaves found and configured.\n", ctx->slavecount);

         printf("segments : %d : %ld %ld %ld %ld\n",
                group->nsegments,
                group->IOsegment[0],
                group->IOsegment[1],
                group->IOsegment[2],
                group->IOsegment[3]);

         /* Configure distributed clocks */
         mappingdone = 1;
         ecx_configdc(ctx);

         /* Add all CoE slaves to cyclic mailbox handler */
         int sdoslave = -1;
         for (int si = 1; si <= ctx->slavecount; si++)
         {
            ec_slavet *slave = &ctx->slavelist[si];
            if (slave->CoEdetails > 0)
            {
               ecx_slavembxcyclic(ctx, si);
               sdoslave = si;
               printf(" Slave %d added to cyclic mailbox handler\n", si);
            }
         }

         /* Let network sync to clocks */
         dorun = 1;
         os_tick_sleep(1000);

         /* Go to operational state */
         ctx->slavelist[0].state = EC_STATE_OPERATIONAL;
         ecx_writestate(ctx, 0);
         ecx_statecheck(ctx, 0, EC_STATE_OPERATIONAL, EC_TIMEOUTSTATE);

         if (ctx->slavelist[0].state != EC_STATE_OPERATIONAL)
         {
            ecx_readstate(ctx);
            for (int si = 1; si <= ctx->slavecount; si++)
            {
               ec_slavet *slave = &ctx->slavelist[si];
               if (slave->state != EC_STATE_OPERATIONAL)
               {
                  printf("Slave %d State=0x%2.2x StatusCode=0x%4.4x : %s\n",
                         si,
                         slave->state,
                         slave->ALstatuscode,
                         ec_ALstatuscode2string(slave->ALstatuscode));
               }
            }
         }
         else
         {
            int size;

            printf("EtherCAT OP\n");
            inOP = TRUE;

            /* acyclic loop 5000 x 20ms = 100s */
            for (int i = 0; i < 5000; i++)
            {
               printf("Processdata cycle %5d , Wck %3d, DCtime %12 %s, dt %8 %s, O:",
                      cycle,
                      wkc,
                      u64_to_str(ctx->DCtime),
					  u64_to_str(timeerror));

               size = group->Obytes < 8 ? group->Obytes : 8;
               for (int j = 0; j < size; j++)
               {
                  printf(" %2.2x", *(ctx->slavelist[0].outputs + j));
               }

               printf(" I:");
               size = group->Ibytes < 8 ? group->Ibytes : 8;
               for (int j = 0; j < size; j++)
               {
                  printf(" %2.2x", *(ctx->slavelist[0].inputs + j));
               }

               printf("\r");
               fflush(stdout);

               /* Demonstrate SDO access from other threads */
               uint32_t value = 0;
               int size = sizeof(value);
               if (sdoslave > 0)
               {
                  value = 0;
                  int sdo_wkc = ecx_SDOread(ctx, sdoslave, 0x1018, 0x02, FALSE, &size, &value, EC_TIMEOUTRXM);
                  (void)sdo_wkc;
               }

               os_tick_sleep(20);
            }
            printf("\n");
            dorun = 0;
            inOP = FALSE;
         }

         /* Go to SAFE_OP */
         printf("EtherCAT to SAFE_OP\n");
         ctx->slavelist[0].state = EC_STATE_SAFE_OP;
         ecx_writestate(ctx, 0);
         ecx_statecheck(ctx, 0, EC_STATE_SAFE_OP, EC_TIMEOUTSTATE);

         /* Go to INIT state */
         printf("EtherCAT to INIT\n");
         ctx->slavelist[0].state = EC_STATE_INIT;
         ecx_writestate(ctx, 0);
         ecx_statecheck(ctx, 0, EC_STATE_INIT, EC_TIMEOUTSTATE);
      }
   }

   // Free allocated memory
   os_free(ctx);
   os_free(IOmap);
}

int run_ec_sample(int argc, char *argv[])
{
   printf("SOEM (Simple Open EtherCAT Master)\nec_sample\n");

   if (argc > 2)
      cycletime = atoi(argv[2]) * 1000;

   if (argc > 1)
   {
      /* create thread to handle slave error handling in OP */
      thread1 = os_thread_create("soem_op", OS_PRIORITY_NORMAL, 32000, ecatcheck, argv[1]);
      
      /* create process data thread */
      threadrt = os_thread_create("soem_rt", OS_PRIORITY_ABOVENORMAL, 32000, ecatthread, NULL);
   }
   else
   {
      ec_adaptert *adapter = NULL;
      ec_adaptert *head = NULL;
      printf("Usage: ec_sample ifname1 [cycletime]\n");
      printf("ifname = eth0 for example\n");
      printf("cycletime in us\n");

      printf("\nAvailable adapters:\n");
      head = adapter = ec_find_adapters();
      while (adapter != NULL)
      {
         printf("    - %s  (%s)\n", adapter->name, adapter->desc);
         adapter = adapter->next;
      }
      ec_free_adapters(head);
   }

   printf("End program\n");
   return (0);
}

/* start xmc48 led demo on default interface */
int _cmd_ecsample(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    run_ec_sample(argc, argv);
    return 0;
}

const shell_cmd_t cmd_ecsample = {
		.cmd = _cmd_ecsample,
		.name = "ecsample",
		.help_short = "Run ec sample",
		.help_long = "",
};

SHELL_CMD(cmd_ecsample);