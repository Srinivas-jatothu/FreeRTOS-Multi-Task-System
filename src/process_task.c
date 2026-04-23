#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "process_task.h"
#include "shared_types.h"
#include "watchdog_task.h"

extern QueueHandle_t     xRawQueue;
extern QueueHandle_t     xProcQueue;
extern SemaphoreHandle_t xConsoleMutex;

/* Calibration coefficients */
#define TEMP_OFFSET   0.5f
#define TEMP_SCALE    0.98f
#define HUM_OFFSET    1.2f
#define HUM_SCALE     1.01f

static void calibrate( const SensorReading_t *raw, ProcessedData_t *out )
{
    out->temperature_c = ( raw->temperature_raw + TEMP_OFFSET ) * TEMP_SCALE;
    out->humidity_pct  = ( raw->humidity_raw    + HUM_OFFSET  ) * HUM_SCALE;
    out->timestamp_ms  = raw->timestamp_ms;
    out->sensor_id     = raw->sensor_id;
}

static void check_alerts( ProcessedData_t *data )
{
    data->alert_triggered = false;
    data->alert_msg[0]    = '\0';

    if( data->temperature_c > TEMP_MAX_C )
    {
        data->alert_triggered = true;
        snprintf( data->alert_msg, sizeof( data->alert_msg ),
                  "OVERHEAT: %.1f C (max=%.1f C)", data->temperature_c, TEMP_MAX_C );
    }
    else if( data->temperature_c < TEMP_MIN_C )
    {
        data->alert_triggered = true;
        snprintf( data->alert_msg, sizeof( data->alert_msg ),
                  "FREEZE: %.1f C (min=%.1f C)", data->temperature_c, TEMP_MIN_C );
    }
    else if( data->humidity_pct > HUMIDITY_MAX_PCT )
    {
        data->alert_triggered = true;
        snprintf( data->alert_msg, sizeof( data->alert_msg ),
                  "HIGH HUMIDITY: %.1f%% (max=%.1f%%)", data->humidity_pct, HUMIDITY_MAX_PCT );
    }
}

void vProcessTask( void *pvParameters )
{
    (void) pvParameters;
    SensorReading_t raw;
    ProcessedData_t processed;

    for( ;; )
    {
        /* Block until a raw reading arrives — zero CPU usage while waiting */
        if( xQueueReceive( xRawQueue, &raw, portMAX_DELAY ) == pdPASS )
        {
            calibrate( &raw, &processed );
            check_alerts( &processed );

            if( xSemaphoreTake( xConsoleMutex, pdMS_TO_TICKS( 10 ) ) == pdTRUE )
            {
                if( processed.alert_triggered )
                {
                    printf( "[PROCESS] t=%lums  T=%.2f C  H=%.2f%%  *** ALERT: %s ***\n",
                            (unsigned long)processed.timestamp_ms,
                            processed.temperature_c,
                            processed.humidity_pct,
                            processed.alert_msg );
                }
                else
                {
                    printf( "[PROCESS] t=%lums  T=%.2f C  H=%.2f%%  OK\n",
                            (unsigned long)processed.timestamp_ms,
                            processed.temperature_c,
                            processed.humidity_pct );
                }
                xSemaphoreGive( xConsoleMutex );
            }

            /* Forward to log queue */
            xQueueSend( xProcQueue, &processed, pdMS_TO_TICKS( 50 ) );

            /* Kick watchdog */
            vWatchdogKick( TASK_PROCESS );
        }
    }
}
