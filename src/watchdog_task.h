#ifndef WATCHDOG_TASK_H
#define WATCHDOG_TASK_H

#include "FreeRTOS.h"
#include "task.h"
#include "shared_types.h"

void vWatchdogTask( void *pvParameters );
void vWatchdogKick( TaskID_t taskId );

#endif /* WATCHDOG_TASK_H */
