/*
 * app_web.c
 *
 *  Created on: Dec 5, 2026
 *      Author: dkroeske
 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "FreeRTOS.h"
#include "task.h"
#include "event_groups.h"

#include "lwip/api.h"

#include "app_lwip.h"
#include "web_page.h"
#include "app_web.h"
#include "ws2812.h"
#include "app_config.h"

extern EventGroupHandle_t AppLwipEvents;

/* Koppel deze variabelen aan je eigen artnet.c / ws2812.c struct */

extern node_config_t g_node_cfg;
extern node_status_t g_node_stat;

/* ************************************************************************** */
static void parse_post_data(char *body)
/*
short   :
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
    char *p;
    if ((p = strstr(body, "leds=")) != NULL) {
        int val = atoi(p + 5);
        if (val >= 1 && val <= 512) g_node_cfg.num_leds = (uint16_t)val;
    }
    if ((p = strstr(body, "uni=")) != NULL) {
    	g_node_cfg.universe = (uint8_t)atoi(p + 4);
    }
    if ((p = strstr(body, "order=")) != NULL) {
    	g_node_cfg.color_order = (uint8_t)atoi(p + 6);
    }
    /* TODO: Roep hier je functie aan om instellingen in Flash op te slaan */
}

/* ************************************************************************** */
void AppWebTask(void *args) {
    (void)args;
    struct netconn *conn, *newconn;
    err_t err;

    /* Wacht tot DHCP of Static IP actief is (zoals in jouw app_lwip.c) */
    xEventGroupWaitBits(AppLwipEvents, EVT_IP_ADDR_SET, pdFALSE, pdTRUE, portMAX_DELAY);

    conn = netconn_new(NETCONN_TCP);
    netconn_bind(conn, IP_ADDR_ANY, 80);
    netconn_listen(conn);

    for (;;) {
        err = netconn_accept(conn, &newconn);
        if (err == ERR_OK) {
            struct netbuf *inbuf;
            char *buf;
            u16_t buflen;

            if (netconn_recv(newconn, &inbuf) == ERR_OK) {
                netbuf_data(inbuf, (void **)&buf, &buflen);

                /* Route 1: Live JSON Status */
                if (strncmp(buf, "GET /status.json", 16) == 0) {
                    char json[160];
                    int len = snprintf(json, sizeof(json),
                        "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nConnection: close\r\n\r\n"
                        "{\"ip\":\"192.168.1.50\",\"pkt\":%lu,\"uni\":%u,\"leds\":%u,\"fps\":%u,\"order\":%u}",
						g_node_stat.artnet_packets, g_node_cfg.universe, g_node_cfg.num_leds, g_node_stat.fps, g_node_cfg.color_order);
                    netconn_write(newconn, json, len, NETCONN_COPY);
                }
                /* Route 2: Formulier Opslaan */
                else if (strncmp(buf, "POST /save", 10) == 0) {
                    /* Zoek het einde van de HTTP headers (\r\n\r\n) */
                    char *body = strstr(buf, "\r\n\r\n");
                    if (body != NULL) {
                        /* Zorg voor null-termination binnen buffer */
                        char temp[256] = {0};
                        size_t copy_len = buflen - (body + 4 - buf);
                        if (copy_len >= sizeof(temp)) copy_len = sizeof(temp) - 1;
                        memcpy(temp, body + 4, copy_len);
                        parse_post_data(temp);
                    }
                    /* Stuur browser direct terug naar hoofdpagina */
                    const char *redir = "HTTP/1.1 303 See Other\r\nLocation: /\r\nConnection: close\r\n\r\n";
                    netconn_write(newconn, redir, strlen(redir), NETCONN_NOCOPY);
                }
                /* Route 3: Hoofdpagina (GET /) */
                else {
                    const char *hdr = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n";
                    netconn_write(newconn, hdr, strlen(hdr), NETCONN_NOCOPY);
                    netconn_write(newconn, INDEX_HTML, strlen(INDEX_HTML), NETCONN_NOCOPY);
                }
                netbuf_delete(inbuf);
            }
            netconn_close(newconn);
            netconn_delete(newconn);
        }
    }
}

/* ************************************************************************** */
app_status_t web_init(void)
/*
short   : Starts the webserver
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
    static bool initialized = false;

    /* Only run single webserver task */
    if (initialized)
    {
        return EXEC_STATUS_INIT_OK;
    }

	if (xTaskCreate(AppWebTask, "WebTask", APP_WEB_TASK_STACK,
				  NULL, APP_WEB_TASK_PRIO, NULL) != pdPASS)
	{
		return EXEC_STATUS_ERROR;
	}

	initialized = true;
	return EXEC_STATUS_INIT_OK;
}


