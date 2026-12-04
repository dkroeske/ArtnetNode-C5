/* ****************************************************************************
Simple logger function, handy for debugging. Will output INFO, ERROR or WARNING
to UARTS2 on the NUCLEO-C5A3ZG board (this is the usb-c virtual com-port)

It uses the FreeRTOS queue mechanism with low priority task. Based on the STM32
example code for the C5A3ZG

(c) dkroeske@gmail.com

v1.0    22NOV2026 Initial code
******************************************************************************/
#include <string.h>
#include <stdbool.h>

#include "app_logger.h"

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

typedef struct
{
	size_t len;
	char buf[APP_LOGGER_MAX_MSG_LEN];
} app_log_msg_t;

static QueueHandle_t LogQueue = NULL;
volatile uint32_t log_drops = 0;


/* ************************************************************************** */
unsigned long app_log_get_tick(void)
/*
short   : Little helper for the APP_LOG macro in app_logger.h
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
	return (unsigned long)xTaskGetTickCount();
}


/* ************************************************************************** */
static void LoggerTask(void *argument)
/*
short   :
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
	(void)argument;  // Not used

	app_log_msg_t msg;

	for (;;)
	{
		hal_uart_handle_t *p_usart2 = mx_usart2_uart_gethandle();
		if (xQueueReceive(LogQueue, &msg, portMAX_DELAY) == pdTRUE)
		{
			if (p_usart2 != NULL)
			{
				HAL_UART_Transmit(p_usart2, (uint8_t *)msg.buf, (uint16_t)msg.len, 100U);
			}
		}
	}
}

/* ************************************************************************** */
void app_log_send(const char *msg, size_t len)
/*
short   :
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
	if (LogQueue == NULL)
	{
		return;
	}

	app_log_msg_t _msg;
	if (len > APP_LOGGER_MAX_MSG_LEN)
	{
		len = APP_LOGGER_MAX_MSG_LEN;
	}
	memcpy(_msg.buf, msg, len);
	_msg.len = len;

	if (xQueueSend(LogQueue, &_msg, 0U) != pdTRUE)
	{
		/* Oeps, logQueue is full, drop log. Needs to be fixed? */
		log_drops++;
	}
}



/* ************************************************************************** */
app_status_t app_logger_init(void)
/*
short   : Init the logger, setup the logger thread
inputs  :
outputs :
notes   :
version : DMK. Intial code
***************************************************************************** */
{
    static bool initialized = false;

    if (initialized)
    {
        return EXEC_STATUS_INIT_OK;
    }

	LogQueue = xQueueCreate(APP_LOGGER_QUEUE_DEPTH, sizeof(app_log_msg_t));
	if (LogQueue == NULL)
	{
		return EXEC_STATUS_ERROR;
	}

	if (xTaskCreate(LoggerTask, "LoggerTask", APP_LOGGER_TASK_STACK,
				  NULL, APP_LOGGER_TASK_PRIO, NULL) != pdPASS)
	{
		vQueueDelete(LogQueue);
		LogQueue = NULL;
		return EXEC_STATUS_ERROR;
	}

	initialized = true;
	return EXEC_STATUS_INIT_OK;
}
