/**
  ******************************************************************************
  * @file  lwipopts_user.h
  * @brief User overrides for LwIP options
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the mx_lwip_license.md file
  * in the same directory as the generated code.
  * If no mx_lwip_license.md file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

#ifndef LWIPOPTS_USER_H
#define LWIPOPTS_USER_H

/*
 * Define here any LwIP option that should override the defaults from lwipopts.h.
 * This file is generated once as a configuration file and can then be customized.
 */


/* Netconn API inschakelen voor de webserver taak */
//#undef LWIP_NETCONN
//#define LWIP_NETCONN                1

/* Voldoende TCP-verbindingen en Netconn-structuren voor browser polling */
#undef MEMP_NUM_TCP_PCB
#define MEMP_NUM_TCP_PCB            10

#undef MEMP_NUM_NETCONN
#define MEMP_NUM_NETCONN            10

/* Mailboxes voor Netconn + FreeRTOS */
#undef DEFAULT_TCP_RECVMBOX_SIZE
#define DEFAULT_TCP_RECVMBOX_SIZE   8

#undef DEFAULT_ACCEPTMBOX_SIZE
#define DEFAULT_ACCEPTMBOX_SIZE     8

/* Heap geheugen (12 KB) */
#undef MEM_SIZE
#define MEM_SIZE                    (12 * 1024)


#endif /* LWIPOPTS_USER_H */
