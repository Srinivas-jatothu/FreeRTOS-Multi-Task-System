#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "sensor_task.h"
#include "shared_types.h"
#include "watchdog_task.h"

extern QueueHandle_t     xRawQueue;
extern SemaphoreHandle_t xConsoleMutex;

/* Simulate sinusoidal temperature with small noise */
static float simulate_temperature( uint32_t tick )
{
    float base  = 25.0f + 10.0f * sinf( (float)tick / 5000.0f );
    float noise = ( (float)( rand() % 100 ) - 50 ) / 100.0f;
    return base + noise;
}

/* Simulate humidity with cosine wave */
static float simulate_humidity( uint32_t tick )
{
    float base  = 60.0f + 20.0f * cosf( (float)tick / 7000.0f );
    float noise = ( (float)( rand() % 100 ) - 50 ) / 50.0f;
    return base + noise;
}

void vSensorTask( void *pvParameters )
{
    (void) pvParameters;
    SensorReading_t  reading;
    TickType_t       xLastWakeTime = xTaskGetTickCount();
    const TickType_t xPeriod       = pdMS_TO_TICKS( 1000 ); /* 1 Hz */
    uint32_t         sampleCount   = 0;

    for( ;; )
    {
        /* Fill reading */
        reading.timestamp_ms    = xTaskGetTickCount();
        reading.sensor_id       = 0;
        reading.temperature_raw = simulate_temperature( reading.timestamp_ms );
        reading.humidity_raw    = simulate_humidity( reading.timestamp_ms );
        sampleCount++;

        /* Push to queue — wait up to 100ms if full */
        if( xQueueSend( xRawQueue, &reading, pdMS_TO_TICKS( 100 ) ) != pdPASS )
        {
            if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
            {
                printf( "[SENSOR] WARNING: Queue full, dropping sample #%lu\n",
                        (unsigned long)sampleCount );
                xSemaphoreGive( xConsoleMutex );
            }
        }
        else
        {
            if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
            {
                printf( "[SENSOR] #%lu t=%lums  T=%.2f C  H=%.2f%%\n",
                        (unsigned long)sampleCount,
                        (unsigned long)reading.timestamp_ms,
                        reading.temperature_raw,
                        reading.humidity_raw );
                xSemaphoreGive( xConsoleMutex );
            }
        }

        /* Kick watchdog so it knows this task is alive */
        vWatchdogKick( TASK_SENSOR );

        /* Precise 1Hz period — prevents timing drift */
        vTaskDelayUntil( &xLastWakeTime, xPeriod );
    }
}
