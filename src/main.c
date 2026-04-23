#include <stdio.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "shared_types.h"
#include "sensor_task.h"
#include "process_task.h"
#include "log_task.h"
#include "watchdog_task.h"
#include "cli_task.h"

/* ── Global RTOS object handles ─────────────────────── */
QueueHandle_t     xRawQueue;
QueueHandle_t     xProcQueue;
SemaphoreHandle_t xLogMutex;
SemaphoreHandle_t xConsoleMutex;
TaskHandle_t      xTaskHandles[TASK_COUNT];

int main( void )
{
    printf("[MAIN] Initializing FreeRTOS Sensor Pipeline...\n");
    printf("[MAIN] Tick rate: %lu Hz\n", (unsigned long)configTICK_RATE_HZ);

    /* Create queues */
    xRawQueue  = xQueueCreate( RAW_QUEUE_SIZE,  sizeof(SensorReading_t) );
    xProcQueue = xQueueCreate( PROC_QUEUE_SIZE, sizeof(ProcessedData_t) );
    configASSERT( xRawQueue  != NULL );
    configASSERT( xProcQueue != NULL );

    /* Create mutexes */
    xLogMutex     = xSemaphoreCreateMutex();
    xConsoleMutex = xSemaphoreCreateMutex();
    configASSERT( xLogMutex     != NULL );
    configASSERT( xConsoleMutex != NULL );

    /* Create tasks */
    xTaskCreate( vSensorTask,   "SensorTask",   512, NULL, 3, &xTaskHandles[TASK_SENSOR]  );
    xTaskCreate( vProcessTask,  "ProcessTask",  512, NULL, 2, &xTaskHandles[TASK_PROCESS] );
    xTaskCreate( vLogTask,      "LogTask",      512, NULL, 1, &xTaskHandles[TASK_LOG]     );
    xTaskCreate( vWatchdogTask, "WatchdogTask", 512, NULL, 3, NULL );
    xTaskCreate( vCLITask,      "CLITask",      512, NULL, 1, NULL );

    printf("[MAIN] Tasks created: %lu\n",
           ( unsigned long ) uxTaskGetNumberOfTasks() );
    printf("[MAIN] Starting scheduler...\n\n");

    vTaskStartScheduler();

    /* Should never reach here */
    printf("[MAIN] ERROR: Scheduler exited!\n");
    return 1;
}

/* ── Fault hooks ─────────────────────────────────────── */
void vApplicationMallocFailedHook( void )
{
    printf("[ERROR] Heap allocation failed! Increase configTOTAL_HEAP_SIZE.\n");
    configASSERT( pdFALSE );
}

void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName )
{
    (void) xTask;
    printf("[ERROR] Stack overflow in task: %s\n", pcTaskName);
    configASSERT( pdFALSE );
}
