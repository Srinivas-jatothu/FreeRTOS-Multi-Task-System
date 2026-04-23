#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "cli_task.h"
#include "shared_types.h"
#include "log_task.h"

extern SemaphoreHandle_t xConsoleMutex;
extern TaskHandle_t      xTaskHandles[TASK_COUNT];

static void print_task_stats( void )
{
    char statsBuf[512];
    vTaskList( statsBuf );

    if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 50 ) ) == pdTRUE )
    {
        printf( "\n[CLI] ===== TASK STATUS =====\n" );
        printf( "Name            State  Pri  Stack  Num\n" );
        printf( "-------------------------------------------\n" );
        printf( "%s", statsBuf );
        printf( "[CLI] Log entries stored: %lu\n", (unsigned long)ulLogGetCount() );
        printf( "[CLI] ===========================\n\n" );
        xSemaphoreGive( xConsoleMutex );
    }
}

void vCLITask( void *pvParameters )
{
    (void) pvParameters;

    /* Print stats every 10 seconds */
    const TickType_t xInterval = pdMS_TO_TICKS( 10000 );
    TickType_t       xLastWake = xTaskGetTickCount();

    /* Wait for other tasks to start first */
    vTaskDelay( pdMS_TO_TICKS( 5000 ) );

    for( ;; )
    {
        print_task_stats();
        vTaskDelayUntil( &xLastWake, xInterval );
    }
}
