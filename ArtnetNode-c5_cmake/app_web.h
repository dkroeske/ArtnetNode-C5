/*
 * app_web.h
 *
 *  Created on: Dec 5, 2026
 *      Author: dkroeske
 */

#ifndef ARTNETNODE_C5_CMAKE_APP_WEB_H_
#define ARTNETNODE_C5_CMAKE_APP_WEB_H_

#define APP_WEB_TASK_PRIO	(tskIDLE_PRIORITY + 10U)
#define APP_WEB_TASK_STACK	1024U

app_status_t web_init(void);

#endif /* ARTNETNODE_C5_CMAKE_APP_WEB_H_ */
