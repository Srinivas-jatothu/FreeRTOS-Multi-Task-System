#ifndef LOG_TASK_H
#define LOG_TASK_H

#include "FreeRTOS.h"
#include "task.h"

void     vLogTask( void *pvParameters );
uint32_t ulLogGetCount( void );

#endif /* LOG_TASK_H */
