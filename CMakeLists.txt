cmake_minimum_required(VERSION 3.13)
project(RescueRobots CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(rescue ${SOURCES} "src/File_I/parameterData_I.cpp" "src/File_I/InputData.h" "src/File_I/LocationData_I.h" "src/File_I/LocationData_I.cpp" "src/File_I/ConnectionData_I.h" "src/File_I/ConnectionData_I.cpp" "src/File_I/ConnectionList_I.h" "src/File_I/ConnectionList_I.cpp" "src/File_I/RobotData_I.h" "src/File_I/RobotData_I.cpp" "src/File_I/requestsData_I.h" "src/File_I/requestData_I.cpp" "src/File_I/EventData_I.cpp")
target_include_directories(rescue PRIVATE src)

if(MSVC)
  target_compile_options(rescue PRIVATE /W4)
  target_compile_definitions(rescue PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
  target_compile_options(rescue PRIVATE -Wall -Wextra)
endif()