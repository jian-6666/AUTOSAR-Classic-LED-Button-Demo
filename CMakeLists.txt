cmake_minimum_required(VERSION 3.14)
project(Autosar_Classic_LED_Button_Demo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    include/common
    include/drivers
    include/iohwab
    include/rte
    include/services
    include/app
)

set(SOURCES
    src/common/Logger.cpp
    src/drivers/Port.cpp
    src/drivers/Dio.cpp
    src/iohwab/IoHwAb.cpp
    src/rte/Rte.cpp
    src/services/Scheduler.cpp
    src/app/ButtonLedController.cpp
    src/main.cpp
)

add_executable(Autosar_Classic_LED_Button_Demo ${SOURCES})
