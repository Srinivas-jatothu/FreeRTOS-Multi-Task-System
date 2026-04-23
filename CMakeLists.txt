cmake_minimum_required(VERSION 3.16)
project(freertos_pipeline C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -g -O0")

# ── FreeRTOS Kernel paths ────────────────────────────────────
set(FREERTOS_KERNEL_DIR ${CMAKE_SOURCE_DIR}/FreeRTOS-Kernel)

set(FREERTOS_SOURCES
    ${FREERTOS_KERNEL_DIR}/tasks.c
    ${FREERTOS_KERNEL_DIR}/queue.c
    ${FREERTOS_KERNEL_DIR}/list.c
    ${FREERTOS_KERNEL_DIR}/timers.c
    ${FREERTOS_KERNEL_DIR}/event_groups.c
    ${FREERTOS_KERNEL_DIR}/stream_buffer.c
    ${FREERTOS_KERNEL_DIR}/portable/MemMang/heap_4.c
    ${FREERTOS_KERNEL_DIR}/portable/ThirdParty/GCC/Posix/port.c
    ${FREERTOS_KERNEL_DIR}/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c
)

set(FREERTOS_INCLUDES
    ${FREERTOS_KERNEL_DIR}/include
    ${FREERTOS_KERNEL_DIR}/portable/ThirdParty/GCC/Posix
    ${FREERTOS_KERNEL_DIR}/portable/ThirdParty/GCC/Posix/utils
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

# ── Application sources ──────────────────────────────────────
set(APP_SOURCES
    src/main.c
    src/sensor_task.c
    src/process_task.c
    src/log_task.c
    src/watchdog_task.c
    src/cli_task.c
)

add_executable(pipeline ${APP_SOURCES} ${FREERTOS_SOURCES})
target_include_directories(pipeline PRIVATE ${FREERTOS_INCLUDES})
target_link_libraries(pipeline pthread m)

# ── Tests ────────────────────────────────────────────────────
enable_testing()
add_subdirectory(tests)
