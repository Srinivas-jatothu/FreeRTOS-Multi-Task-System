#ifndef SHARED_TYPES_H
#define SHARED_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/* ── Raw sensor reading (produced by SensorTask) ─────── */
typedef struct {
    float    temperature_raw;   /* Simulated ADC value, uncalibrated */
    float    humidity_raw;      /* Simulated ADC value, uncalibrated */
    uint32_t timestamp_ms;      /* FreeRTOS tick count               */
    uint8_t  sensor_id;         /* Which sensor (0-3)                */
} SensorReading_t;

/* ── Processed reading (produced by ProcessTask) ────── */
typedef struct {
    float    temperature_c;     /* Calibrated Celsius                */
    float    humidity_pct;      /* 0.0 - 100.0 %                     */
    uint32_t timestamp_ms;
    uint8_t  sensor_id;
    bool     alert_triggered;   /* True if out of safe range         */
    char     alert_msg[64];
} ProcessedData_t;

/* ── Task IDs for watchdog tracking ─────────────────── */
typedef enum {
    TASK_SENSOR  = 0,
    TASK_PROCESS = 1,
    TASK_LOG     = 2,
    TASK_COUNT   = 3
} TaskID_t;

/* ── Queue sizes ─────────────────────────────────────── */
#define RAW_QUEUE_SIZE   10
#define PROC_QUEUE_SIZE  10

/* ── Alert thresholds ───────────────────────────────── */
#define TEMP_MAX_C       45.0f
#define TEMP_MIN_C       -5.0f
#define HUMIDITY_MAX_PCT 90.0f

#endif /* SHARED_TYPES_H */
