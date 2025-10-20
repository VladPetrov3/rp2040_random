cmake_minimum_required(VERSION 3.12)

# Name project
SET(ProjectName rp2040_random)

# Set any variables required for importing libraries
SET(FREERTOS_KERNEL_PATH ${CMAKE_CURRENT_SOURCE_DIR}/lib/FreeRTOS-Kernel)

# Import those libraries
include(pico_sdk_import.cmake)
include(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)

# Define project
project(${ProjectName})

# Initialize the Raspberry Pi Pico SDK
pico_sdk_init()

# Список всех исходных файлов
# Список всех исходных файлов
set(SOURCES
    hal/hal_uart.c
    hal/hal_adc.c  
    hal/hal_time.c
    bsd/board.c
    app/main.c
    app/cli_cmds.c
    app/rng.c
    app/app_tasks.c
    third_party/embedded-cli/cli.c
)
add_executable(${PROJECT_NAME} ${SOURCES})

# ПОДКЛЮЧАЕМ ЗАГОЛОВКИ
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/hal
    ${CMAKE_CURRENT_SOURCE_DIR}/bsd
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party/embedded-cli
    ${FREERTOS_KERNEL_PATH}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ЛИНКУЕМ БИБЛИОТЕКИ
target_link_libraries(${PROJECT_NAME}
    pico_stdlib
    hardware_uart
    hardware_adc
    hardware_timer
    hardware_irq
    hardware_clocks
    FreeRTOS-Kernel
    FreeRTOS-Kernel-Heap4
)

pico_set_program_name(${PROJECT_NAME} ${PROJECT_NAME})
pico_add_extra_outputs(${PROJECT_NAME})
# if you have anything in "lib" folder then uncomment below - remember to add a CMakeLists.txt
# file to the "lib" directory
#add_subdirectory(lib)