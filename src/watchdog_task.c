#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "watchdog_task.h"
#include "shared_types.h"

extern SemaphoreHandle_t xConsoleMutex;

#define WATCHDOG_TIMEOUT_MS   5000
#define WATCHDOG_CHECK_MS     2000

static volatile TickType_t s_lastSeen[ TASK_COUNT ] = { 0 };

static const char * const taskNames[ TASK_COUNT ] = {
    "SensorTask",
    "ProcessTask",
    "LogTask"
};

void vWatchdogKick( TaskID_t taskId )
{
    if( taskId < TASK_COUNT )
    {
        s_lastSeen[ taskId ] = xTaskGetTickCount();
    }
}

void vWatchdogTask( void *pvParameters )
{
    (void) pvParameters;
    TickType_t xLastCheck = xTaskGetTickCount();

    /* Give tasks time to start before first check */
    vTaskDelay( pdMS_TO_TICKS( 3000 ) );

    for( ;; )
    {
        vTaskDelayUntil( &xLastCheck, pdMS_TO_TICKS( WATCHDOG_CHECK_MS ) );

        TickType_t now   = xTaskGetTickCount();
        int        allOk = 1;

        for( int i = 0; i < TASK_COUNT; i++ )
        {
            TickType_t elapsed = now - s_lastSeen[ i ];

            if( elapsed > pdMS_TO_TICKS( WATCHDOG_TIMEOUT_MS ) )
            {
                allOk = 0;
                if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
                {
                    printf( "[WATCHDOG] WARNING: %s appears hung! "
                            "Last seen %lu ms ago.\n",
                            taskNames[ i ],
                            (unsigned long)elapsed );
                    xSemaphoreGive( xConsoleMutex );
                }
            }
        }

        if( allOk )
        {
            if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
            {
                printf( "[WATCHDOG] All tasks healthy.\n" );
                xSemaphoreGive( xConsoleMutex );
            }
        }
    }
}
