cmake_minimum_required(VERSION 3.16)

project(modbus_tb LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ชี้ไปยัง ModbusLib build directory
set(ModbusLib_DIR ${CMAKE_CURRENT_SOURCE_DIR}/ModbusLib/cmake_build_linux_release)

# Include ModbusLib
link_directories(${ModbusLib_DIR})
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/ModbusLib/src)

add_executable(main main.cpp)

# ลิงก์ libmodbus
target_link_libraries(main
    PRIVATE
        modbus          # จาก libmodbus
)
