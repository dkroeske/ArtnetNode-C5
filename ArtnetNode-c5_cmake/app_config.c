/*
 * app_config.c
 *
 *  Created on: Dec 5, 2026
 *      Author: dkroeske
 */

/* ****************************************************************************
Config, defaults etc for the ArtnetNode-C5 app

(c) dkroeske@gmail.com

v1.0    05DEC2026 Initial code
******************************************************************************/
#include <string.h>
#include <stdbool.h>

#include "app_config.h"

node_config_t g_node_cfg = {
    .num_leds    = 150,
    .universe    = 0,
    .color_order = 0
};

node_status_t g_node_stat = {
    .artnet_packets = 0,
    .fps            = 0
};
