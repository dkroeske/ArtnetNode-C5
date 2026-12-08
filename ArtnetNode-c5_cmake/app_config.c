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

#include "app_config.h"
#include "stm32c5xx_hal_flash.h"
#include "stm32c5xx_hal_icache.h"
#include "mx_flash.h"
#include "mx_icache.h"

#include <string.h>
#include <stdbool.h>
#include "main.h"

#define CONFIG_FLASH_ADDR   0x080FE000UL
#define CONFIG_PAGE_SIZE    8192UL

ArtNetConfig_t g_config;

/* ************************************************************************** */
static void config_set_defaults(void) {
/*
short   : Config set default
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
	memset(&g_config, 0, sizeof(ArtNetConfig_t));
    g_config.magic          = CONFIG_MAGIC_NUMBER;
    g_config.led_count      = 170;
    g_config.start_universe = 8;
    g_config.color_order    = 0;
}

/* ************************************************************************** */
app_status_t config_init() {
/*
short   : Init the logger, setup the logger thread
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
	// 1. Lees de 16 bytes rechtstreeks uit Flash naar RAM
    memcpy(&g_config, (const void *)CONFIG_FLASH_ADDR, sizeof(ArtNetConfig_t));

    // 2. Controleer of er al geldige data staat (of dat Flash nog leeg / 0xFF is)
    if (g_config.magic != CONFIG_MAGIC_NUMBER ||
        g_config.led_count == 0 ||
        g_config.led_count > 340 ||
        g_config.start_universe > 32767) {

        // Eerste keer opstarten of ongeldige data -> laad defaults & sla direct op
        config_set_defaults();
        return config_save();
    }

    return EXEC_STATUS_INIT_OK; // Succesvol geladen uit Flash
}

/* ************************************************************************** */
app_status_t config_save(void)
/*
short   : Save config to flash
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
    hal_status_t status;

    // Haal de door MX2 aangemaakte handles op
    hal_flash_handle_t *hflash = mx_flash_gethandle();
    hal_icache_handle_t *hicache = mx_icache_gethandle();

    if (hflash == NULL) {
        return EXEC_STATUS_ERROR;
    }

    g_config.magic = CONFIG_MAGIC_NUMBER;

    // 1. Schakel ICACHE uit tijdens Flash-operaties
    if (hicache != NULL) {
        HAL_ICACHE_Stop(hicache);
    }

    // 2. Ontgrendel de Flash-interface
    HAL_FLASH_ITF_Unlock(HAL_FLASH);

    // 3. Wis de laatste 8 KB pagina
    status = HAL_FLASH_EraseByAddr(hflash, CONFIG_FLASH_ADDR, CONFIG_PAGE_SIZE, 1000U);

    if (status != HAL_OK) {
        HAL_FLASH_ITF_Lock(HAL_FLASH);
        if (hicache != NULL) {
            HAL_ICACHE_Start(hicache, 0U);
        }
        return -1;
    }

    // 4. Schrijf de 16-byte struct weg (Quad-word)
    status = HAL_FLASH_ProgramByAddr(hflash,
                                     CONFIG_FLASH_ADDR,
                                     (const uint32_t *)&g_config,
                                     sizeof(ArtNetConfig_t), 1000U);

    // 5. Vergrendel Flash en zet ICACHE weer aan
    HAL_FLASH_ITF_Lock(HAL_FLASH);
    if (hicache != NULL) {
        HAL_ICACHE_Start(hicache, 0U);
    }

    if (status != HAL_OK) {
        return CONFIG_MAGIC_NUMBER;
    }

    return EXEC_STATUS_INIT_OK; // Succesvol opgeslagen
}



