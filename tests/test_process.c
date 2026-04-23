#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/* ── Replicate logic from process_task.c for isolated testing ── */
#define TEMP_MAX_C       45.0f
#define TEMP_MIN_C       -5.0f
#define HUMIDITY_MAX_PCT 90.0f
#define TEMP_OFFSET      0.5f
#define TEMP_SCALE       0.98f
#define HUM_OFFSET       1.2f
#define HUM_SCALE        1.01f

typedef struct {
    float temperature_c;
    float humidity_pct;
    bool  alert_triggered;
    char  alert_msg[64];
} TestData_t;

static void calibrate_and_check( float raw_t, float raw_h, TestData_t *out )
{
    out->temperature_c    = ( raw_t + TEMP_OFFSET ) * TEMP_SCALE;
    out->humidity_pct     = ( raw_h + HUM_OFFSET  ) * HUM_SCALE;
    out->alert_triggered  = false;
    out->alert_msg[0]     = '\0';

    if( out->temperature_c > TEMP_MAX_C )
    {
        out->alert_triggered = true;
        snprintf( out->alert_msg, sizeof(out->alert_msg),
                  "OVERHEAT: %.1f C", out->temperature_c );
    }
    else if( out->temperature_c < TEMP_MIN_C )
    {
        out->alert_triggered = true;
        snprintf( out->alert_msg, sizeof(out->alert_msg),
                  "FREEZE: %.1f C", out->temperature_c );
    }
    else if( out->humidity_pct > HUMIDITY_MAX_PCT )
    {
        out->alert_triggered = true;
        snprintf( out->alert_msg, sizeof(out->alert_msg),
                  "HIGH HUMIDITY: %.1f%%", out->humidity_pct );
    }
}

/* ── Test cases ─────────────────────────────────────────────── */
static void test_normal_range( void )
{
    TestData_t d;
    calibrate_and_check( 25.0f, 60.0f, &d );
    assert( d.temperature_c > 20.0f && d.temperature_c < 30.0f );
    assert( d.humidity_pct  > 55.0f && d.humidity_pct  < 70.0f );
    assert( d.alert_triggered == false );
    printf( "  PASS: test_normal_range\n" );
}

static void test_overheat_alert( void )
{
    TestData_t d;
    calibrate_and_check( 50.0f, 60.0f, &d );
    assert( d.alert_triggered == true );
    assert( strstr( d.alert_msg, "OVERHEAT" ) != NULL );
    printf( "  PASS: test_overheat_alert\n" );
}

static void test_freeze_alert( void )
{
    TestData_t d;
    calibrate_and_check( -10.0f, 60.0f, &d );
    assert( d.alert_triggered == true );
    assert( strstr( d.alert_msg, "FREEZE" ) != NULL );
    printf( "  PASS: test_freeze_alert\n" );
}

static void test_high_humidity_alert( void )
{
    TestData_t d;
    calibrate_and_check( 25.0f, 92.0f, &d );
    assert( d.alert_triggered == true );
    assert( strstr( d.alert_msg, "HIGH HUMIDITY" ) != NULL );
    printf( "  PASS: test_high_humidity_alert\n" );
}

static void test_calibration_accuracy( void )
{
    TestData_t d;
    /* (0.0 + 0.5) * 0.98 = 0.49 */
    calibrate_and_check( 0.0f, 0.0f, &d );
    assert( d.temperature_c > 0.48f && d.temperature_c < 0.50f );
    printf( "  PASS: test_calibration_accuracy\n" );
}

static void test_boundary_temp_max( void )
{
    TestData_t d;
    /* Just below max — should NOT alert */
    calibrate_and_check( 44.0f, 50.0f, &d );
    assert( d.alert_triggered == false );
    printf( "  PASS: test_boundary_temp_max\n" );
}

static void test_boundary_humidity_max( void )
{
    TestData_t d;
    /* Just above humidity max — should alert */
    calibrate_and_check( 25.0f, 95.0f, &d );
    assert( d.alert_triggered == true );
    printf( "  PASS: test_boundary_humidity_max\n" );
}

int main( void )
{
    printf( "\n========================================\n" );
    printf( "  Unit Tests: Process & Calibration Logic\n" );
    printf( "========================================\n" );

    test_normal_range();
    test_overheat_alert();
    test_freeze_alert();
    test_high_humidity_alert();
    test_calibration_accuracy();
    test_boundary_temp_max();
    test_boundary_humidity_max();

    printf( "========================================\n" );
    printf( "  ALL 7 TESTS PASSED\n" );
    printf( "========================================\n\n" );
    return 0;
}
