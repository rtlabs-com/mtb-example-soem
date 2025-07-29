/*
 * This software is dual-licensed under GPLv3 and a commercial
 * license. See the file LICENSE.md distributed with this software for
 * full license information.
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <stdlib.h>
#include <time.h>

#include "osal.h"
#include "osal_rt.h"
#include "soem/soem.h"
#include "rte_shell.h"
#include "utils.h"

#include "cyhal.h"
#include "cybsp.h"

#define EC_TIMEOUTMON 500

static char * IOmap = NULL;
static os_thread_t * op_thread;
static os_thread_t * main_thread;
static int expectedWKC;
static boolean needlf;
static volatile int wkc;
static boolean inOP;
static uint8 currentgroup = 0;
static uint32_t soem_cycle_us = 1000; /* default 1 ms */
static ecx_contextt *g_ctx = NULL; // Change to a pointer

typedef struct __attribute__ ((packed))
{

   uint16_t OUT_GEN_INT1; // 0x7000:01
   uint16_t OUT_GEN_INT2; // 0x7000:02
   uint16_t OUT_GEN_INT3; // 0x7000:03
   uint16_t OUT_GEN_INT4; // 0x7000:04

   uint8_t OUT_GEN_Bit1 : 1; // 0x7000:05
   uint8_t OUT_GEN_Bit2 : 1;
   uint8_t OUT_GEN_Bit3 : 1;
   uint8_t OUT_GEN_Bit4 : 1;
   uint8_t OUT_GEN_Bit5 : 1;
   uint8_t OUT_GEN_Bit6 : 1;
   uint8_t OUT_GEN_Bit7 : 1;
   uint8_t OUT_GEN_Bit8 : 1;
} slave_out_pdo_t;

typedef struct __attribute__ ((packed))
{

   uint16_t IN_GEN_INT1; // 0x6000:01
   uint16_t IN_GEN_INT2; // 0x6000:02
   uint16_t IN_GEN_INT3; // 0x6000:03
   uint16_t IN_GEN_INT4; // 0x6000:04

   uint8_t IN_GEN_Bit1 : 1; // 0x6000:05
   uint8_t IN_GEN_Bit2 : 1;
   uint8_t IN_GEN_Bit3 : 1;
   uint8_t IN_GEN_Bit4 : 1;
   uint8_t IN_GEN_Bit5 : 1;
   uint8_t IN_GEN_Bit6 : 1;
   uint8_t IN_GEN_Bit7 : 1;
   uint8_t IN_GEN_Bit8 : 1;
} slave_in_pdo_t;

static void set_bits_from_pattern (slave_out_pdo_t * leds, uint8_t pattern)
{
   leds->OUT_GEN_Bit1 = (pattern >> 0) & 1;
   leds->OUT_GEN_Bit2 = (pattern >> 1) & 1;
   leds->OUT_GEN_Bit3 = (pattern >> 2) & 1;
   leds->OUT_GEN_Bit4 = (pattern >> 3) & 1;
   leds->OUT_GEN_Bit5 = (pattern >> 4) & 1;
   leds->OUT_GEN_Bit6 = (pattern >> 5) & 1;
   leds->OUT_GEN_Bit7 = (pattern >> 6) & 1;
   leds->OUT_GEN_Bit8 = (pattern >> 7) & 1;
}

static const uint8_t led_pattern[] = {
   0b00000001,
   0b00000011,
   0b00000110,
   0b00001100,
   0b00011000,
   0b00110000,
   0b01100000,
   0b11000000,
   0b10000000,
   0b11000000,
   0b01100000,
   0b00110000,
   0b00011000,
   0b00001100,
   0b00000110,
   0b00000011,
};

__attribute__((unused))
static void dump_xmc48_slave_io (int slave_no, uint64_t ts, int wkc)
{
   slave_out_pdo_t * out = (slave_out_pdo_t *)g_ctx->slavelist[slave_no].outputs;
   slave_in_pdo_t * in = (slave_in_pdo_t *)g_ctx->slavelist[slave_no].inputs;

   printf (
      "TS=%s wkc:%d IN:I1=%u I2=%u I3=%u I4=%u B=%u%u%u%u%u%u%u%u "
      "OUT:O1=%u O2=%u O3=%u O4=%u B=%u%u%u%u%u%u%u%u\r",
      u64_to_str (ts),
      wkc,
      in->IN_GEN_INT1,
      in->IN_GEN_INT2,
      in->IN_GEN_INT3,
      in->IN_GEN_INT4,
      in->IN_GEN_Bit8,
      in->IN_GEN_Bit7,
      in->IN_GEN_Bit6,
      in->IN_GEN_Bit5,
      in->IN_GEN_Bit4,
      in->IN_GEN_Bit3,
      in->IN_GEN_Bit2,
      in->IN_GEN_Bit1,
      out->OUT_GEN_INT1,
      out->OUT_GEN_INT2,
      out->OUT_GEN_INT3,
      out->OUT_GEN_INT4,
      out->OUT_GEN_Bit8,
      out->OUT_GEN_Bit7,
      out->OUT_GEN_Bit6,
      out->OUT_GEN_Bit5,
      out->OUT_GEN_Bit4,
      out->OUT_GEN_Bit3,
      out->OUT_GEN_Bit2,
      out->OUT_GEN_Bit1);
   needlf = TRUE;
}

/* icicle effect using soft pwm dimming */
static void icicle_dimming_effect (slave_out_pdo_t * leds)
{
   /** Parameters **/
   const uint8_t NUM_LEDS = 8;
   const uint8_t MAX_BRIGHTNESS = 28;     /** Resolution of PWM & dimming **/
   const uint8_t MIN_DRIP_DELAY = 3;      /** Minimum drip delay **/
   const uint8_t MAX_DRIP_DELAY = 12;     /** Maximum drip delay **/
   const uint8_t DIM_SPEED = 1;           /** Fade step size **/
   const uint8_t DIM_DELAY_STEPS = 2;     /** How often to fade **/
   const uint8_t DRIP_RESTART_GAP = 1;    /** Shorter interval between drips **/

   /** Static state **/
   static uint8_t brightness[8] = {0};
   static uint8_t pwm_counter = 0;
   static int8_t drip_pos = -MAX_DRIP_DELAY;
   static uint8_t drip_tick_counter = 0;
   static uint8_t drip_delay = MAX_DRIP_DELAY;
   static uint8_t dim_delay_counter = 0;

   /** Software PWM output **/
   leds->OUT_GEN_Bit1 = (brightness[0] > pwm_counter);
   leds->OUT_GEN_Bit2 = (brightness[1] > pwm_counter);
   leds->OUT_GEN_Bit3 = (brightness[2] > pwm_counter);
   leds->OUT_GEN_Bit4 = (brightness[3] > pwm_counter);
   leds->OUT_GEN_Bit5 = (brightness[4] > pwm_counter);
   leds->OUT_GEN_Bit6 = (brightness[5] > pwm_counter);
   leds->OUT_GEN_Bit7 = (brightness[6] > pwm_counter);
   leds->OUT_GEN_Bit8 = (brightness[7] > pwm_counter);

   pwm_counter = (pwm_counter + 1) % MAX_BRIGHTNESS;

   /** Exit early for PWM cycle **/
   if (pwm_counter != 0)
      return;

   /** Gradual dimming **/
   if (++dim_delay_counter >= DIM_DELAY_STEPS)
   {
      dim_delay_counter = 0;
      for (int i = 0; i < NUM_LEDS; i++)
      {
         if (brightness[i] >= DIM_SPEED)
            brightness[i] -= DIM_SPEED;
         else
            brightness[i] = 0;
      }
   }

   /** Handle dripping animation **/
   if (++drip_tick_counter >= drip_delay)
   {
      drip_tick_counter = 0;
      drip_pos++;

      if (drip_pos >= 0 && drip_pos < NUM_LEDS)
      {
         brightness[drip_pos] = MAX_BRIGHTNESS;

         if (drip_pos - 1 >= 0)
            brightness[drip_pos - 1] = MAX_BRIGHTNESS * 2 / 3;

         if (drip_pos - 2 >= 0)
            brightness[drip_pos - 2] = MAX_BRIGHTNESS / 3;

         /** Randomize the drip delay with more variation **/
         drip_delay = (rand() % (MAX_DRIP_DELAY - MIN_DRIP_DELAY + 1)) + MIN_DRIP_DELAY;
      }

      /** Reset after full drip cycle **/
      if (drip_pos >= NUM_LEDS + DRIP_RESTART_GAP)
      {
         drip_pos = -MAX_DRIP_DELAY;
         drip_delay = MAX_DRIP_DELAY;
      }
   }
}

static void traveling_led_effect (slave_out_pdo_t * leds)
{
   static int current_slave = 1;   // Start with the first slave
   static int current_led = 0;     // Start with the first LED (output position)
   static uint8_t pwm_counter = 0; // For timing control
   const uint8_t NUM_LEDS = 8;     // Number of LEDs per slave

   // Clear all LEDs on all slaves
   for (int slave = 1; slave <= g_ctx->slavecount; slave++)
   {
      slave_out_pdo_t * out = (slave_out_pdo_t *)g_ctx->slavelist[slave].outputs;
      if (out == NULL)
      {
         continue; // Skip if no outputs are mapped for this slave
      }
      out->OUT_GEN_Bit1 = 0;
      out->OUT_GEN_Bit2 = 0;
      out->OUT_GEN_Bit3 = 0;
      out->OUT_GEN_Bit4 = 0;
      out->OUT_GEN_Bit5 = 0;
      out->OUT_GEN_Bit6 = 0;
      out->OUT_GEN_Bit7 = 0;
      out->OUT_GEN_Bit8 = 0;
   }

   // Get the current slave's outputs
   slave_out_pdo_t * out = (slave_out_pdo_t *)g_ctx->slavelist[current_slave].outputs;
   if (out != NULL)
   {
      // Light up the current LED
      switch (current_led)
      {
      case 0:
         out->OUT_GEN_Bit1 = 1;
         break;
      case 1:
         out->OUT_GEN_Bit2 = 1;
         break;
      case 2:
         out->OUT_GEN_Bit3 = 1;
         break;
      case 3:
         out->OUT_GEN_Bit4 = 1;
         break;
      case 4:
         out->OUT_GEN_Bit5 = 1;
         break;
      case 5:
         out->OUT_GEN_Bit6 = 1;
         break;
      case 6:
         out->OUT_GEN_Bit7 = 1;
         break;
      case 7:
         out->OUT_GEN_Bit8 = 1;
         break;
      }
   }

   // Advance to the next LED position
   pwm_counter++;
   if (pwm_counter >= 10)
   { // Adjust timing as needed
      pwm_counter = 0;
      current_led++;
      if (current_led >= NUM_LEDS)
      {
         current_led = 0;
         current_slave++;
         if (current_slave > g_ctx->slavecount)
         {
            current_slave = 1; // Loop back to the first slave
         }
      }
   }
}

/** Callback type for custom effects **/
typedef void (*custom_effect_callback_t) (slave_out_pdo_t * leds);

/** Control structure for the active LED effect **/
typedef struct
{
   const char * name;       // Name of the effect
   uint8_t update_interval; // Update interval for the effect
   uint8_t step;            // Current step in the pattern
   uint8_t call_count;      // Call count for timing updates
   const uint8_t * pattern; // Pointer to the bit pattern (if applicable)
   uint8_t pattern_length;  // Length of the bit pattern
   custom_effect_callback_t callback; // Callback for custom effects
} led_effect_t;

static led_effect_t led_effects[] = {
    {"Bounce", 40, 0, 0, led_pattern, 16, NULL},
    {"Icicle", 0, 0, 0, NULL, 0, icicle_dimming_effect},
    {"Traveling LED", 10, 0, 0, NULL, 0, traveling_led_effect}
};

#define MAX_EFFECTS                                                            \
   (sizeof (led_effects) / sizeof (led_effects[0])) /** Total number of        \
                                                       effects **/

/** Global state for the active effect **/
static int active_effect_id = 0; // Current active effect ID

/** Function to set the active LED effect **/
static void set_active_led_effect (int direction)
{
   static int effect_old = -1;

   if (direction > 0)
      direction = 1;
   else if (direction < 0)
      direction = -1;
   else
      direction = 0;

   /** Update the active effect ID **/
   active_effect_id = (active_effect_id + direction + MAX_EFFECTS) % MAX_EFFECTS;

   if (active_effect_id != effect_old)
   {
      printf (
         "Set active LED effect to [%d] (%s)\n",
         active_effect_id,
         led_effects[active_effect_id].name);
      effect_old = active_effect_id;

      // Reset step and call count for the new effect
      led_effects[active_effect_id].step = 0;
      led_effects[active_effect_id].call_count = 0;
   }
}

/** Function to run the currently active LED effect on all slaves **/
static void run_active_led_effect (void)
{
   led_effect_t * effect = &led_effects[active_effect_id]; // Get the control block for the active effect

   effect->call_count++;
   if (effect->call_count < effect->update_interval)
   {
      return; // Wait until the update interval is reached
   }
   effect->call_count = 0;

   for (int slave = 1; slave <= g_ctx->slavecount; slave++)
   {
      slave_out_pdo_t * out = (slave_out_pdo_t *)g_ctx->slavelist[slave].outputs;

      if (out == NULL)
      {
         continue; // Skip if no outputs are mapped for this slave
      }

      if (g_ctx->slavelist[slave].state != EC_STATE_OPERATIONAL)
      {
         // continue;
      }

      /** Execute the current active effect **/
      if (effect->pattern != NULL)
      {
         // Pattern-based effect
         set_bits_from_pattern (out, effect->pattern[effect->step]);
      }
      else if (effect->callback != NULL)
      {
         // Custom effect using callback
         effect->callback (out);
      }
   }

   // Advance to the next step in the pattern for pattern-based effects
   if (effect->pattern != NULL)
   {
      effect->step = (effect->step + 1) % effect->pattern_length;
   }
}

static void monitor_slave_buttons (void)
{
   static uint8_t prev_bit1[EC_MAXSLAVE] = {0}; // Store previous state for each slave
   static uint8_t prev_bit2[EC_MAXSLAVE] = {0};
   static uint8_t initialized[EC_MAXSLAVE] = {0};
   for (int slave = 1; slave <= g_ctx->slavecount; slave++)
   {
      slave_in_pdo_t * input = (slave_in_pdo_t *)g_ctx->slavelist[slave].inputs;

      if (input == NULL)
      {
         continue; // Skip if no inputs are mapped for this slave
      }

      // Skip initial state changes
      if (!initialized[slave])
      {
         prev_bit1[slave] = input->IN_GEN_Bit1;
         prev_bit2[slave] = input->IN_GEN_Bit2;
         initialized[slave] = 1;
         continue;
      }

      // Check button 1 state
      if (input->IN_GEN_Bit1 != prev_bit1[slave])
      {
         prev_bit1[slave] = input->IN_GEN_Bit1;
         if (input->IN_GEN_Bit1 == 1)
         {
            set_active_led_effect (1); // Next LED pattern
         }
      }

      // Check button 2 state
      if (input->IN_GEN_Bit2 != prev_bit2[slave])
      {
         prev_bit2[slave] = input->IN_GEN_Bit2;
         if (input->IN_GEN_Bit2 == 1)
         {
            set_active_led_effect (-1); // Previous LED pattern
         }
      }
   }
}

#define ENABLE_SOEM_TIMING_MEASUREMENTS

#ifdef ENABLE_SOEM_TIMING_MEASUREMENTS
#include "tdbg.h"

static tdbg_timetracker_t main_loop_timing;
static uint32_t timing_jitter_threshold_us = 6;
/* when set the indication led is immediately reset allowing
   to see how often jitter is exceeded */
static bool timing_jitter_led_reset = 0;

/* start xmc48 led demo on default interface */
int _cmd_xmc48timing(int argc, char *argv[])
{
	if (argc>1)
	{
    	int jitter_us = atoi(argv[1]);
    	if (jitter_us > 0)
    	{
        	printf("Setting XMC48 SOEM acceptable jitter to %d microseconds.\n", jitter_us);
        	timing_jitter_threshold_us = jitter_us;
    	}
    	if (argc > 2)
    	{
			int led_reset = atoi(argv[2]);
        	printf("Setting XMC48 SOEM jitter indicator to autoreset %d\n", led_reset);			
			timing_jitter_led_reset = led_reset;			
		}
	}
 	printf("soem cycle timing (jitter threshold %ld, led autoreset %d)\n", timing_jitter_threshold_us, timing_jitter_led_reset);
	tdbg_ttrack_dump("soem_main_cycle", &main_loop_timing);
	tdbg_ttrack_reset(&main_loop_timing);	
	return 0;	
}

const shell_cmd_t cmd_xmc48timing = {
		.cmd = _cmd_xmc48timing,
		.name = "tim",
		.help_short = "show soem loop timing",
		.help_long = "",
};

SHELL_CMD(cmd_xmc48timing);
#endif

static void soem_main_thread (void * arg)
{
    int i, oloop, iloop, chk;
    char *ifname = (char *)arg;
    needlf = FALSE;
    inOP = FALSE;

    printf("Starting XMC48 led demo (SOEM 2.0 API)\n");

    IOmap = os_malloc(4096);
    if (!IOmap)
    {
        printf("Failed to allocate IOMap\n");
        return;
    }

    // Dynamically allocate memory for g_ctx
    g_ctx = (ecx_contextt *)os_malloc(sizeof(ecx_contextt));
    if (!g_ctx)
    {
        printf("Failed to allocate memory for g_ctx\n");
        os_free(IOmap);
        return;
    }

    memset(g_ctx, 0, sizeof(ecx_contextt)); // Initialize memory

    /* initialise SOEM, bind socket to ifname */
    if (ecx_init(g_ctx, ifname))
    {
        printf("ecx_init on %s succeeded.\n", ifname);

        /* find and auto-config slaves */
        if (ecx_config_init(g_ctx) > 0)
        {
            printf("%d slaves found and configured.\n", g_ctx->slavecount);

            /* In SOEM 2.0, mapping alignment/overlap is configured via context.
             * For now we always use standard mapping. */
            ecx_config_map_group(g_ctx, IOmap, 0);

            ecx_configdc(g_ctx);

            printf("Slaves mapped, state to SAFE_OP.\n");
            /* wait for all slaves to reach SAFE_OP state */
            ecx_statecheck(g_ctx, 0, EC_STATE_SAFE_OP, EC_TIMEOUTSTATE * 4);

            oloop = g_ctx->slavelist[0].Obytes;
            if ((oloop == 0) && (g_ctx->slavelist[0].Obits > 0))
                oloop = 1;
            if (oloop > 8)
                oloop = 8;
            iloop = g_ctx->slavelist[0].Ibytes;
            if ((iloop == 0) && (g_ctx->slavelist[0].Ibits > 0))
                iloop = 1;
            if (iloop > 8)
                iloop = 8;

            printf(
                "segments : %d : %ld %ld %ld %ld\n",
                g_ctx->grouplist[0].nsegments,
                (long)g_ctx->grouplist[0].IOsegment[0],
                (long)g_ctx->grouplist[0].IOsegment[1],
                (long)g_ctx->grouplist[0].IOsegment[2],
                (long)g_ctx->grouplist[0].IOsegment[3]);

            printf("Request operational state for all slaves\n");
            expectedWKC = (g_ctx->grouplist[0].outputsWKC * 2) + g_ctx->grouplist[0].inputsWKC;
            printf("Calculated workcounter %d\n", expectedWKC);
            g_ctx->slavelist[0].state = EC_STATE_OPERATIONAL;
            /* send one valid process data to make outputs in slaves happy*/
            ecx_send_processdata(g_ctx);
            ecx_receive_processdata(g_ctx, EC_TIMEOUTRET);
            /* request OP state for all slaves */
            ecx_writestate(g_ctx, 0);
            chk = 200;
            /* wait for all slaves to reach OP state */
            do
            {
                ecx_send_processdata(g_ctx);
                ecx_receive_processdata(g_ctx, EC_TIMEOUTRET);
                ecx_statecheck(g_ctx, 0, EC_STATE_OPERATIONAL, 50000);
            } while (chk-- && (g_ctx->slavelist[0].state != EC_STATE_OPERATIONAL));

            if (g_ctx->slavelist[0].state == EC_STATE_OPERATIONAL)
            {
                printf("Operational state reached for all slaves.\n");
                inOP = TRUE;

                printf("starting soem cycle @ %ld us\n", soem_cycle_us);

                /* setup cycle timing to using precise wait timer */
                uint32_t next_deadline;

                /* cyclic loop */
                while (1)
                {
                    os_cycle_init(soem_cycle_us, &next_deadline);

                    ecx_send_processdata(g_ctx);
                    wkc = ecx_receive_processdata(g_ctx, EC_TIMEOUTRET);

                    if (wkc >= expectedWKC)
                    {
                        monitor_slave_buttons();
                        run_active_led_effect();
                    }

                    os_wait_until_deadline_us(next_deadline);
                }
                inOP = FALSE;
            }
            else
            {
                printf("Not all slaves reached operational state.\n");
                ecx_readstate(g_ctx);
                for (i = 1; i <= g_ctx->slavecount; i++)
                {
                    if (g_ctx->slavelist[i].state != EC_STATE_OPERATIONAL)
                    {
                        printf(
                            "Slave %d State=0x%2.2x StatusCode=0x%4.4x : %s\n",
                            i,
                            g_ctx->slavelist[i].state,
                            g_ctx->slavelist[i].ALstatuscode,
                            ec_ALstatuscode2string(g_ctx->slavelist[i].ALstatuscode));
                    }
                }
            }
            printf("\nRequest init state for all slaves\n");
            g_ctx->slavelist[0].state = EC_STATE_INIT;
            /* request INIT state for all slaves */
            ecx_writestate(g_ctx, 0);
        }
        else
        {
            printf("No slaves found!\n");
        }
        printf("End demo, close socket\n");
        /* stop SOEM, close socket */
        ecx_close(g_ctx);
    }
    else
    {
        printf("No socket connection on %s\nExecute as root\n", ifname);
    }

    // Free allocated memory
    os_free(g_ctx);
    os_free(IOmap);
}

static void ecatcheck (void * arg)
{
   int slave;
   (void)arg; /* Not used */

   while (1)
   {
      if (inOP && ((wkc < expectedWKC) || g_ctx->grouplist[currentgroup].docheckstate))
      {
         if (needlf)
         {
            needlf = FALSE;
            printf ("\n");
         }
         /* one or more slaves are not responding */
         g_ctx->grouplist[currentgroup].docheckstate = FALSE;
         ecx_readstate (g_ctx);
         for (slave = 1; slave <= g_ctx->slavecount; slave++)
         {
            if ((g_ctx->slavelist[slave].group == currentgroup) &&
                (g_ctx->slavelist[slave].state != EC_STATE_OPERATIONAL))
            {
               g_ctx->grouplist[currentgroup].docheckstate = TRUE;
               if (g_ctx->slavelist[slave].state == (EC_STATE_SAFE_OP + EC_STATE_ERROR))
               {
                  printf ("ERROR : slave %d is in SAFE_OP + ERROR, attempting ack.\n", slave);
                  g_ctx->slavelist[slave].state = (EC_STATE_SAFE_OP + EC_STATE_ACK);
                  ecx_writestate (g_ctx, slave);
               }
               else if (g_ctx->slavelist[slave].state == EC_STATE_SAFE_OP)
               {
                  printf ("WARNING : slave %d is in SAFE_OP, change to OPERATIONAL.\n", slave);
                  g_ctx->slavelist[slave].state = EC_STATE_OPERATIONAL;
                  ecx_writestate (g_ctx, slave);
               }
               else if (g_ctx->slavelist[slave].state > EC_STATE_NONE)
               {
                  if (ecx_reconfig_slave (g_ctx, slave, EC_TIMEOUTMON))
                  {
                     g_ctx->slavelist[slave].islost = FALSE;
                     printf ("MESSAGE : slave %d reconfigured\n", slave);
                  }
               }
               else if (!g_ctx->slavelist[slave].islost)
               {
                  /* re-check state */
                  ecx_statecheck (g_ctx, slave, EC_STATE_OPERATIONAL, EC_TIMEOUTRET);
                  if (g_ctx->slavelist[slave].state == EC_STATE_NONE)
                  {
                     g_ctx->slavelist[slave].islost = TRUE;
                     printf ("ERROR : slave %d lost\n", slave);
                  }
               }
            }
            if (g_ctx->slavelist[slave].islost)
            {
               if (g_ctx->slavelist[slave].state == EC_STATE_NONE)
               {
                  if (ecx_recover_slave (g_ctx, slave, EC_TIMEOUTMON))
                  {
                     g_ctx->slavelist[slave].islost = FALSE;
                     printf ("MESSAGE : slave %d recovered\n", slave);
                  }
               }
               else
               {
                  g_ctx->slavelist[slave].islost = FALSE;
                  printf ("MESSAGE : slave %d found\n", slave);
               }
            }
         }
         if (!g_ctx->grouplist[currentgroup].docheckstate)
            printf ("OK : all slaves resumed OPERATIONAL.\n");
      }
      os_tick_sleep (10000);
   }
}

int run_xmc48_demo (char *iface)
{
   printf ("SOEM (Simple Open EtherCAT Master)\nXMC48 Led Demo (SOEM 2.0)\n");

   /* seed pseudo random generator */
   srand((unsigned int)time(NULL));

   /* create thread to handle slave error handling in OP,
    * thread prio needs to be higher than soem thread to ensure execution
    * when soem thread sleeps */
   op_thread = os_thread_create ("soem_op", OS_PRIORITY_NORMAL, 4096, &ecatcheck, NULL);

   /* create main soem thread */
   main_thread = os_thread_create ("soem_main", OS_PRIORITY_ABOVENORMAL, 4096*3, &soem_main_thread, iface);

   return (0);
}


/* start xmc48 led demo on default interface */
int _cmd_xmc48demo(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
	run_xmc48_demo("eth0");
	return 0;
}

const shell_cmd_t cmd_xmc48demo = {
		.cmd = _cmd_xmc48demo,
		.name = "xmc48demo",
		.help_short = "Run XMC48 LED demo",
		.help_long = "",
};

SHELL_CMD(cmd_xmc48demo);

/* start xmc48 led demo on default interface */
int _cmd_xmc48cycle(int argc, char *argv[])
{
    if (argc > 1)
    {
        int period = atoi(argv[1]); // Convert the argument to an integer
        if (period > 0)
        {
            printf("Setting XMC48 SOEM cycle period to %d microseconds.\n", period);
            // Update the cycle period (assuming a global or configurable variable);
            soem_cycle_us = period;
        }
        else
        {
            printf("Invalid period. Please provide a positive integer value.\n");
        }
    }
    else
    {
        printf("Usage: xmc48cycle <period_in_microseconds>\n");
    }
    return 0;
}

const shell_cmd_t cmd_xmc48cycle = {
		.cmd = _cmd_xmc48cycle,
		.name = "xmc48cycle",
		.help_short = "Set xmc48 soem cycle period",
		.help_long = "",
};

SHELL_CMD(cmd_xmc48cycle);


