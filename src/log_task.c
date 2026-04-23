#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "log_task.h"
#include "shared_types.h"
#include "watchdog_task.h"

extern QueueHandle_t     xProcQueue;
extern SemaphoreHandle_t xLogMutex;
extern SemaphoreHandle_t xConsoleMutex;

#define LOG_BUFFER_ENTRIES  50

/* Ring buffer — protected by xLogMutex */
static ProcessedData_t s_log_buffer[ LOG_BUFFER_ENTRIES ];
static uint32_t        s_log_head  = 0;
static uint32_t        s_log_count = 0;

void vLogTask( void *pvParameters )
{
    (void) pvParameters;
    ProcessedData_t data;

    for( ;; )
    {
        /* Block until processed data arrives */
        if( xQueueReceive( xProcQueue, &data, portMAX_DELAY ) == pdPASS )
        {
            /* Take mutex before writing to shared ring buffer */
            if( xSemaphoreTake( xLogMutex, portMAX_DELAY ) == pdTRUE )
            {
                s_log_buffer[ s_log_head % LOG_BUFFER_ENTRIES ] = data;
                s_log_head++;
                s_log_count++;
                xSemaphoreGive( xLogMutex );
            }

            if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
            {
                if( data.alert_triggered )
                {
                    printf( "[LOG] !!! ALERT STORED [entry #%lu]: %s !!!\n",
                            (unsigned long)s_log_count,
                            data.alert_msg );
                }
                else
                {
                    printf( "[LOG] Entry #%lu stored  T=%.2f C  H=%.2f%%\n",
                            (unsigned long)s_log_count,
                            data.temperature_c,
                            data.humidity_pct );
                }
                xSemaphoreGive( xConsoleMutex );
            }

            /* Kick watchdog */
            vWatchdogKick( TASK_LOG );
        }
    }
}

uint32_t ulLogGetCount( void )
{
    return s_log_count;
}
