# FreeRTOS Sensor Data Pipeline (Linux/POSIX)

A production-inspired, multi-task embedded application built on the **real FreeRTOS kernel** (POSIX/Linux port). Demonstrates core RTOS concepts: preemptive task scheduling, inter-task communication via queues, mutex/semaphore synchronization, a software watchdog, and GDB multi-thread debugging — all running on Linux without any hardware.

---

## Architecture

    SensorTask (Priority 3)
        |
        |  [xRawQueue - FreeRTOS Queue]
        v
    ProcessTask (Priority 2) -- calibration + alert detection
        |
        |  [xProcQueue - FreeRTOS Queue]
        v
    LogTask (Priority 1) -- ring buffer storage [protected by xLogMutex]

    WatchdogTask (Priority 3) -- monitors all task heartbeats every 2s
    CLITask      (Priority 1) -- prints task status table every 10s

---

## Key Concepts Demonstrated

| Concept | Implementation |
|---|---|
| Preemptive scheduling | 5 tasks across 3 priority levels |
| FreeRTOS Queues | Zero-copy message passing between tasks |
| Mutex | xLogMutex protects shared ring buffer, xConsoleMutex protects printf |
| vTaskDelayUntil() | Drift-free 1Hz periodic sampling in SensorTask |
| Software Watchdog | WatchdogTask detects hung tasks within 5s timeout |
| Stack overflow hook | vApplicationStackOverflowHook catches stack overflows |
| Malloc failure hook | vApplicationMallocFailedHook catches heap exhaustion |
| Unit Testing | 7 CTest unit tests for calibration and alert logic |
| GDB Debugging | All FreeRTOS tasks visible as named Linux threads |
| CI/CD | GitHub Actions builds and tests on every push |

---

## GDB Multi-Thread Debugging

All FreeRTOS tasks are visible as named Linux threads in GDB:

    Id  Thread Name       Frame
     1  Scheduler         sigtimedwait(...)
     2  SensorTask        vSensorTask() at sensor_task.c:60  <- ACTIVE
     3  ProcessTask       futex_wait(...)  <- Blocked on queue
     4  LogTask           futex_wait(...)  <- Blocked on queue
     5  WatchdogTask      futex_wait(...)  <- Blocked on delay
     6  CLITask           futex_wait(...)  <- Blocked on delay
     7  IDLE              futex_wait(...)
     8  Scheduler timer   clock_nanosleep(...)

GDB commands used:

    gdb ./build/pipeline
    (gdb) break sensor_task.c:57
    (gdb) run
    (gdb) info threads
    (gdb) backtrace
    (gdb) print reading.temperature_raw
    (gdb) continue

---

## Sample Output

    [MAIN] Initializing FreeRTOS Sensor Pipeline...
    [MAIN] Tick rate: 1000 Hz
    [MAIN] Tasks created: 5
    [MAIN] Starting scheduler...

    [SENSOR] #1 t=1ms  T=25.33 C  H=80.72%
    [PROCESS] t=1ms  T=25.32 C  H=82.74%  OK
    [LOG] Entry #1 stored  T=25.32 C  H=82.74%
    [WATCHDOG] All tasks healthy.

    [CLI] ===== TASK STATUS =====
    Name            State  Pri  Stack  Num
    CLITask         X      1    507    5
    LogTask         R      1    507    3
    IDLE            R      0    251    6
    WatchdogTask    B      3    507    4
    SensorTask      B      3    507    1
    ProcessTask     B      2    507    2
    [CLI] Log entries stored: 10
    [CLI] ===========================

---

## Build and Run

    git clone --recursive https://github.com/Srinivas-Jatothu/FreeRTOS-Multi-Task-System.git
    cd FreeRTOS-Multi-Task-System
    cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build -j$(nproc)
    ./build/pipeline

## Run Unit Tests

    cd build && ctest --verbose

    Result:
    1: PASS: test_normal_range
    1: PASS: test_overheat_alert
    1: PASS: test_freeze_alert
    1: PASS: test_high_humidity_alert
    1: PASS: test_calibration_accuracy
    1: PASS: test_boundary_temp_max
    1: PASS: test_boundary_humidity_max
    100% tests passed, 0 tests failed out of 1

---

## Project Structure

    FreeRTOS-Multi-Task-System/
    |-- CMakeLists.txt
    |-- FreeRTOSConfig.h
    |-- README.md
    |-- .github/workflows/ci.yml
    |-- src/
    |   |-- main.c
    |   |-- shared_types.h
    |   |-- sensor_task.c/h
    |   |-- process_task.c/h
    |   |-- log_task.c/h
    |   |-- watchdog_task.c/h
    |   └-- cli_task.c/h
    |-- tests/
    |   |-- CMakeLists.txt
    |   └-- test_process.c
    └-- FreeRTOS-Kernel/     <- Official Amazon FreeRTOS kernel (git submodule)

---

## Why This Project

Built as a portfolio project targeting embedded software roles. Demonstrates embedded C fundamentals: RTOS task management, synchronization primitives, fault handling hooks, and GDB multi-thread debugging — running on Linux without dedicated hardware.

## References

- FreeRTOS Official Kernel: https://github.com/FreeRTOS/FreeRTOS-Kernel
- FreeRTOS POSIX/Linux Port: https://www.freertos.org/Documentation/02-Kernel/03-Supported-devices/04-Demos/03-Emulation-and-simulation/Linux/FreeRTOS-simulator-for-Linux
- Mastering the FreeRTOS Real Time Kernel: https://www.freertos.org/Documentation/RTOS_book.html
