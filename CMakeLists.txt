cmake_minimum_required(VERSION 3.28)

set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi.cmake)
set(CMAKE_CXX_SCAN_FOR_MODULES ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Roomba C CXX ASM)

set(NRFX_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/vendor/nrfx)
set(MDK ${NRFX_ROOT}/bsp/stable/mdk)
set(CMSIS ${CMAKE_CURRENT_SOURCE_DIR}/vendor/CMSIS_6)
set(RTT ${CMAKE_CURRENT_SOURCE_DIR}/vendor/RTT)

add_executable(roomba_nrf
   src/main.cpp
    ${MDK}/nrf54l/system_nrf54l.c
    ${MDK}/nrf54l/nrf54lm20a/gcc_startup_nrf54lm20a_application.S
    ${RTT}/RTT/SEGGER_RTT.c
)
target_sources(roomba_nrf
  PRIVATE
    FILE_SET CXX_MODULES FILES
      src/rtt.cppm
)

set(CPU_FLAGS
    -mthumb
    -mcpu=cortex-m33
    -mfpu=fpv5-sp-d16
    -mfloat-abi=hard
)
# set_property(TARGET roomba_nrf PROPERTY CXX_MODULE_STD ON)
target_compile_options(roomba_nrf PRIVATE
    ${CPU_FLAGS}
)
# use linkerscript to know where memory should memory
# include the common one since its referenced
target_link_options(roomba_nrf PRIVATE
    ${CPU_FLAGS}
    "-T${MDK}/nrf54l/nrf54lm20a/nrf54lm20a_xxaa_application.ld"
    "-L${MDK}/common"
    # stub out the stuff like write that newlib wants
    --specs=nano.specs
    --specs=nosys.specs
)
# for whenever code imports nrfx stuff
target_include_directories(roomba_nrf PRIVATE
    .
    ${MDK}
    ${MDK}/common
    ${CMSIS}/CMSIS/Core/Include
    ${RTT}/RTT
    ${RTT}/Config
)
target_compile_definitions(roomba_nrf PRIVATE
    NRF54LM20A_XXAA NRF_APPLICATION
)