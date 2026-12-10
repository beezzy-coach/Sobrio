# Passerelle Sobrio (C++17) : lit des compteurs électriques en Modbus TCP et publie leurs mesures en MQTT.
#
#   cmake -S . -B build && cmake --build build -j
#   ctest --test-dir build --output-on-failure
#
# Aucune dépendance externe : les protocoles Modbus TCP et MQTT 3.1.1 sont implémentés dans src/.
cmake_minimum_required(VERSION 3.16)
project(sobrio_gateway VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_compile_options(-Wall -Wextra -Wpedantic)

add_library(sobrio_core
  src/config.cpp
  src/modbus.cpp
  src/mqtt.cpp
  src/payload.cpp
  src/tcp.cpp
)
target_include_directories(sobrio_core PUBLIC include)

add_executable(sobrio-gateway src/main.cpp)
target_link_libraries(sobrio-gateway PRIVATE sobrio_core)

add_executable(compteur-simule src/meter_sim.cpp)
target_link_libraries(compteur-simule PRIVATE sobrio_core)

enable_testing()
add_executable(gateway_tests tests/tests.cpp)
target_link_libraries(gateway_tests PRIVATE sobrio_core)
add_test(NAME gateway_tests COMMAND gateway_tests)
