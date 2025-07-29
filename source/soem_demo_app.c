/*********************************************************************
 *        _       _         _
 *  _ __ | |_  _ | |  __ _ | |__   ___
 * | '__|| __|(_)| | / _` || '_ \ / __|
 * | |   | |_  _ | || (_| || |_) |\__ \
 * |_|    \__|(_)|_| \__,_||_.__/ |___/
 *
 * http://www.rt-labs.com
 * Copyright 2022 rt-labs AB, Sweden.
 * See LICENSE file in the project root for full license information.
 ********************************************************************/

#include "soem_demo_app.h"

#include "cyhal.h"
#include "cybsp.h"

#include "shell.h"
#include "rte_fs.h"
#include "network.h"
#include "math.h"
#include "osal.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "osal_rt.h"
#include "soem_version.h"

void start_demo (void)
{
   /* initialize osal rt */
   os_time_initialize();
   printf("Please start sample app from command prompt\n");   
}

void shell_print_start_banner (void)
{
   const char DELIMITER_STR[] =
      "----------------------------------------------------------------------";
   /* \x1b[2J\x1b[;H - ANSI ESC sequence for clear screen */
   printf ("\x1b[2J\x1b[;H");
   printf ("\n%s\n", DELIMITER_STR);
   printf (" SOEM Demo\n");
   printf (" Configure communication protocol using this shell. Usage:\n");
   printf ("  'help'       - list of available commands\n");
   printf ("  'help <cmd>' - detailed help\n");
   printf ("  'about'      - for information on this application\n\n");
   printf (" Built : %s\n", __DATE__ " at " __TIME__);
   printf (" Version %s\n", SOEM_VERSION);
   printf ("%s\n\n", DELIMITER_STR);
}

