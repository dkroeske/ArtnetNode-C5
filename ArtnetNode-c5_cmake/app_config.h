/**
  ******************************************************************************
  * File Name          : app_config.h
  * Description        : This file provides the configuration file for the
  *                      application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef APP_CONFIG_H
#define APP_CONFIG_H
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "app.h"

/* DHCP Timeout in milliseconds before assigning static IP address */
#ifndef APP_LWIP_DHCP_TIMEOUT_MS
#define APP_LWIP_DHCP_TIMEOUT_MS                   20000
#endif /*APP_LWIP_DHCP_TIMEOUT*/

/* mDNS hostname to overwrite default one */
#ifndef APP_LWIP_MDNS_HOSTNAME
#define APP_LWIP_MDNS_HOSTNAME                    ""
#endif /*APP_LWIP_MDNS_HOSTNAME*/

/* Manual IP address to set in case of DHCP timeout */
#ifndef APP_LWIP_MANUAL_IP_ADDR
#define APP_LWIP_MANUAL_IP_ADDR                    "192.168.3.162"
#endif /*APP_LWIP_MANUAL_IP_ADDR*/

/* Manual netmask to set in case of DHCP timeout */
#ifndef APP_LWIP_MANUAL_NETMASK
#define APP_LWIP_MANUAL_NETMASK                    "255.255.255.0"
#endif /*APP_LWIP_MANUAL_NETMASK*/

/* Manual gateway address to set in case of DHCP timeout */
#ifndef APP_LWIP_MANUAL_GW_ADDR
#define APP_LWIP_MANUAL_GW_ADDR                    "192.168.3.1"
#endif /*APP_LWIP_MANUAL_GW_ADDR*/

/* DNS server address to set in case of DHCP timeout */
#ifndef APP_LWIP_MANUAL_DNS_ADDR
#define APP_LWIP_MANUAL_DNS_ADDR                   "192.168.3.1"
#endif /*APP_LWIP_MANUAL_DNS_ADDR*/

/* DNS Resolution timeout in milliseconds */
#ifndef APP_LWIP_DNS_RESOLUTION_TIMEOUT_MS
#define APP_LWIP_DNS_RESOLUTION_TIMEOUT_MS         10000
#endif /*APP_LWIP_DNS_RESOLUTION_TIMEOUT_MS*/

/* Delay in millisecond between two current time log */
#ifndef APP_SNTP_CLIENT_SYSTEM_TIME_LOG_PERIOD_MS
#define APP_SNTP_CLIENT_SYSTEM_TIME_LOG_PERIOD_MS  10000
#endif /*APP_SNTP_CLIENT_SYSTEM_TIME_LOG_PERIOD_MS*/

/* SNTP server address */
#ifndef APP_SNTP_SERVER_ADDR
#define APP_SNTP_SERVER_ADDR                 		"pool.ntp.org"
#endif /*APP_SNTP_SERVER_ADDR*/

/* Threads priorities*/
#define APP_LWIP_START_THREAD_PRIO                 	24
#define ARTNET_CLIENT_THREAD_PRIO                	24
#define WS2812_THREAD_PRIO							24


/* Artnet config stuff */
#define CONFIG_MAGIC_NUMBER 0xA7E72026

typedef struct __attribute__((aligned(16))) {
    uint32_t magic;          // 4 bytes: Controlegetal om te checken of Flash geldig is
    uint16_t led_count;      // 2 bytes: Aantal LEDs (1 - 340)
    uint16_t start_universe; // 2 bytes: Start Universe (0 - 32767)
    uint8_t  color_order;    // 1 byte : 0 = GRB, 1 = RGB
    uint8_t  reserved[7];    // 7 bytes: Opvulling tot exact 16 bytes (128-bit quad-word)
} ArtNetConfig_t;

app_status_t config_init(void);
app_status_t config_save(void);


///* Config */
//typedef struct {
//    uint16_t num_leds;
//    uint8_t  universe;
//    uint8_t  color_order; // 0 = GRB, 1 = RGB
//} node_config_t;
//
//typedef struct {
//    uint32_t artnet_packets;
//    uint8_t  fps;
//} node_status_t;


#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* APP_CONFIG_H */
