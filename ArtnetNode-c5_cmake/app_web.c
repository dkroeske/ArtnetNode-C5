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

extern ArtNetConfig_t g_config;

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
    bool changed = false;

    if ((p = strstr(body, "leds=")) != NULL) {
        int val = atoi(p + 5);
        if (val >= 1 && val <= 340) {
        	g_config.led_count = (uint16_t)val;
        	changed = true;
        }
    }

    if ((p = strstr(body, "uni=")) != NULL) {
        int val = atoi(p + 4);
        if (val >= 0 && val <= 32767) {
            g_config.start_universe = (uint16_t)val;
            changed = true;
        }
    }

    if ((p = strstr(body, "order=")) != NULL) {
        int val = atoi(p + 6);
        if (val == 0 || val == 1) {
            g_config.color_order = (uint8_t)val;
            changed = true;
        }
    }

    if (changed) {
        config_save();
    }
}

/* ************************************************************************** */
void AppWebTask(void *args)
/*
short   : Web task, serve http
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
    (void)args;
    struct netconn *conn, *newconn;
    err_t err;

    /* Wacht tot IP-adres actief is */
    xEventGroupWaitBits(AppLwipEvents, EVT_IP_ADDR_SET, pdFALSE, pdTRUE, portMAX_DELAY);

    conn = netconn_new(NETCONN_TCP);
    if (conn == NULL) {
        vTaskDelete(NULL);
        return;
    }

    netconn_bind(conn, IP_ADDR_ANY, 80);
    netconn_listen(conn);

    for (;;) {
        err = netconn_accept(conn, &newconn);
        if (err == ERR_OK) {
            struct netbuf *inbuf = NULL;
            char *buf = NULL;
            u16_t buflen = 0;
            bool do_reboot = false;

            netconn_set_recvtimeout(newconn, 500);

            if (netconn_recv(newconn, &inbuf) == ERR_OK) {
                netbuf_data(inbuf, (void **)&buf, &buflen);

                /* Route 1: Live JSON Status */
                if (buflen >= 16 && strncmp(buf, "GET /status.json", 16) == 0) {
                    uint16_t num_unis = (g_config.led_count + 169) / 170;
                    if (num_unis == 0) num_unis = 1;

                    char uni_str[24];
                    if (num_unis == 1) {
                        snprintf(uni_str, sizeof(uni_str), "%u", g_config.start_universe);
                    } else {
                        snprintf(uni_str, sizeof(uni_str), "%u - %u",
                                 g_config.start_universe,
                                 g_config.start_universe + num_unis - 1);
                    }

                    uint32_t pkt_tens = ws2812_get_status().dmx_cnt / 10;

                    char json_body[140];
                    int json_len = snprintf(json_body, sizeof(json_body),
                        "{\"online\":%u,\"pkt\":%lu,\"uni\":%u,\"uni_str\":\"%s\",\"leds\":%u,\"fps\":%u,\"order\":%u}",
                        ws2812_get_status().online ? 1 : 0,
                        pkt_tens,
                        g_config.start_universe,
                        uni_str,
                        g_config.led_count,
                        ws2812_get_status().fps,
                        g_config.color_order);

                    char resp[256];
                    int resp_len = snprintf(resp, sizeof(resp),
                        "HTTP/1.1 200 OK\r\n"
                        "Content-Type: application/json\r\n"
                        "Content-Length: %d\r\n"
                        "Connection: close\r\n\r\n"
                        "%s",
                        json_len, json_body);

                    netconn_write(newconn, resp, resp_len, NETCONN_COPY);
                }
                /* Route 2: Favicon direct afkappen */
                else if (buflen >= 16 && strncmp(buf, "GET /favicon.ico", 16) == 0) {
                    const char *no_icon =
                        "HTTP/1.1 204 No Content\r\n"
                        "Content-Length: 0\r\n"
                        "Connection: close\r\n\r\n";
                    netconn_write(newconn, no_icon, strlen(no_icon), NETCONN_NOCOPY);
                }
                /* Route 3: Formulier Opslaan (/save) */
                else if (buflen >= 10 && strncmp(buf, "POST /save", 10) == 0) {
                    /* Kopieer pakket veilig naar een null-terminated buffer */
                    char req_copy[512];
                    size_t cpy = (buflen < sizeof(req_copy) - 1) ? buflen : (sizeof(req_copy) - 1);
                    memcpy(req_copy, buf, cpy);
                    req_copy[cpy] = '\0';

                    char temp[256] = {0};
                    char *body = strstr(req_copy, "\r\n\r\n");

                    if (body != NULL && strlen(body + 4) > 0) {
                        strncpy(temp, body + 4, sizeof(temp) - 1);
                    } else {
                        struct netbuf *inbuf2 = NULL;
                        if (netconn_recv(newconn, &inbuf2) == ERR_OK) {
                            char *buf2 = NULL;
                            u16_t buflen2 = 0;
                            netbuf_data(inbuf2, (void **)&buf2, &buflen2);
                            if (buflen2 >= sizeof(temp)) buflen2 = sizeof(temp) - 1;
                            memcpy(temp, buf2, buflen2);
                            temp[buflen2] = '\0';
                            netbuf_delete(inbuf2);
                        }
                    }

                    if (temp[0] != '\0') {
                        parse_post_data(temp);
                    }

                    const char *redir =
                        "HTTP/1.1 303 See Other\r\n"
                        "Location: /\r\n"
                        "Content-Length: 0\r\n"
                        "Connection: close\r\n\r\n";
                    netconn_write(newconn, redir, strlen(redir), NETCONN_NOCOPY);
                    do_reboot = true;
                }
                /* Route 4: Hoofdpagina (GET /) */
                else {
                    size_t body_len = strlen(INDEX_HTML);
                    char hdr[128];
                    int hdr_len = snprintf(hdr, sizeof(hdr),
                        "HTTP/1.1 200 OK\r\n"
                        "Content-Type: text/html\r\n"
                        "Content-Length: %u\r\n"
                        "Connection: close\r\n\r\n",
                        (unsigned int)body_len);

                    netconn_write(newconn, hdr, hdr_len, NETCONN_COPY);
                    netconn_write(newconn, INDEX_HTML, body_len, NETCONN_NOCOPY);
                }

                netbuf_delete(inbuf);
            }

            /* Sluit verbinding altijd netjes één keer af */
            netconn_close(newconn);
            netconn_delete(newconn);

            if (do_reboot) {
                vTaskDelay(pdMS_TO_TICKS(250));
                NVIC_SystemReset();
            }
        }
        else {
            /* Korte pauze als accept faalt (bijv. tijdelijk geheugentekort) */
            vTaskDelay(pdMS_TO_TICKS(10));
        }
    }
}




///* ************************************************************************** */
//void AppWebTask(void *args)
///*
//short   : Web task, serve http
//inputs  :
//outputs :
//notes   :
//version : DMK. Intial code
//***************************************************************************** */
//{
//    (void)args;
//    struct netconn *conn, *newconn;
//    err_t err;
//
//    /* Wacht tot IP-adres actief is */
//    xEventGroupWaitBits(AppLwipEvents, EVT_IP_ADDR_SET, pdFALSE, pdTRUE, portMAX_DELAY);
//
//    conn = netconn_new(NETCONN_TCP);
//    netconn_bind(conn, IP_ADDR_ANY, 80);
//    netconn_listen(conn);
//
//    for (;;) {
//        err = netconn_accept(conn, &newconn);
//        if (err == ERR_OK) {
//            struct netbuf *inbuf;
//            char *buf;
//            u16_t buflen;
//
//            netconn_set_recvtimeout(newconn, 500);
//
//            if (netconn_recv(newconn, &inbuf) == ERR_OK) {
//                netbuf_data(inbuf, (void **)&buf, &buflen);
//
//                /* Route 1: Live JSON Status */
//                if (strncmp(buf, "GET /status.json", 16) == 0) {
//                    uint16_t num_unis = (g_config.led_count + 169) / 170;
//                    if (num_unis == 0) num_unis = 1;
//
//                    char uni_str[24];
//                    if (num_unis == 1) {
//                        snprintf(uni_str, sizeof(uni_str), "%u", g_config.start_universe);
//                    } else {
//                        snprintf(uni_str, sizeof(uni_str), "%u - %u",
//                                 g_config.start_universe,
//                                 g_config.start_universe + num_unis - 1);
//                    }
//
//                    uint32_t pkt_tens = ws2812_get_status().dmx_cnt;
//
//                    char json_body[140];
//                    int json_len = snprintf(json_body, sizeof(json_body),
//                        "{\"online\":%u,\"pkt\":%lu,\"uni\":%u,\"uni_str\":\"%s\",\"leds\":%u,\"fps\":%u,\"order\":%u}",
//                        ws2812_get_status().online ? 1 : 0,
//                        pkt_tens,
//                        g_config.start_universe,
//                        uni_str,
//                        g_config.led_count,
//                        ws2812_get_status().fps,
//                        g_config.color_order);
//
//                    char resp[256];
//                    int resp_len = snprintf(resp, sizeof(resp),
//                        "HTTP/1.1 200 OK\r\n"
//                        "Content-Type: application/json\r\n"
//                        "Content-Length: %d\r\n"
//                        "Connection: close\r\n\r\n"
//                        "%s",
//                        json_len, json_body);
//
//                    netconn_write(newconn, resp, resp_len, NETCONN_COPY);
//                }
//
//                /* Route 2: Favicon direct afkappen */
//                else if (strncmp(buf, "GET /favicon.ico", 16) == 0) {
//                    const char *no_icon =
//                        "HTTP/1.1 204 No Content\r\n"
//                        "Content-Length: 0\r\n"
//                        "Connection: close\r\n\r\n";
//                    netconn_write(newconn, no_icon, strlen(no_icon), NETCONN_NOCOPY);
//                }
//                /* Route 3: Formulier Opslaan (/save) */
//                else if (strncmp(buf, "POST /save", 10) == 0) {
//                    char temp[256] = {0};
//                    char *body = strstr(buf, "\r\n\r\n");
//
//                    if (body != NULL && (buflen > (body + 4 - buf))) {
//                        size_t copy_len = buflen - (body + 4 - buf);
//                        if (copy_len >= sizeof(temp)) copy_len = sizeof(temp) - 1;
//                        memcpy(temp, body + 4, copy_len);
//                    } else {
//                        struct netbuf *inbuf2;
//                        if (netconn_recv(newconn, &inbuf2) == ERR_OK) {
//                            char *buf2;
//                            u16_t buflen2;
//                            netbuf_data(inbuf2, (void **)&buf2, &buflen2);
//                            if (buflen2 >= sizeof(temp)) buflen2 = sizeof(temp) - 1;
//                            memcpy(temp, buf2, buflen2);
//                            netbuf_delete(inbuf2);
//                        }
//                    }
//
//                    if (temp[0] != '\0') {
//                        parse_post_data(temp);
//                    }
//
//                    const char *redir =
//                        "HTTP/1.1 303 See Other\r\n"
//                        "Location: /\r\n"
//                        "Content-Length: 0\r\n"
//                        "Connection: close\r\n\r\n";
//                    netconn_write(newconn, redir, strlen(redir), NETCONN_NOCOPY);
//
//                    netbuf_delete(inbuf);
//                    netconn_close(newconn);
//                    netconn_delete(newconn);
//
//                    /* Wacht kort zodat het TCP-pakket verzonden is en herstart */
//                    vTaskDelay(pdMS_TO_TICKS(250));
//                    NVIC_SystemReset();
//                }
//                /* Route 4: Hoofdpagina (GET /) */
//                else {
//                    size_t body_len = strlen(INDEX_HTML);
//                    char hdr[128];
//                    int hdr_len = snprintf(hdr, sizeof(hdr),
//                        "HTTP/1.1 200 OK\r\n"
//                        "Content-Type: text/html\r\n"
//                        "Content-Length: %u\r\n"
//                        "Connection: close\r\n\r\n",
//                        (unsigned int)body_len);
//
//                    netconn_write(newconn, hdr, hdr_len, NETCONN_COPY);
//                    netconn_write(newconn, INDEX_HTML, body_len, NETCONN_NOCOPY);
//                }
//
//                netbuf_delete(inbuf);
//            }
//            netconn_close(newconn);
//            netconn_delete(newconn);
//        }
//    }
//}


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


