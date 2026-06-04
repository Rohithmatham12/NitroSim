cmake_minimum_required(VERSION 3.20)
project(NitroSim VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(nitrosim
  src/interrupt.cpp
  src/mmio.cpp
  src/scheduler.cpp
  src/vfio.cpp
)
target_include_directories(nitrosim PUBLIC include)

if(MSVC)
  target_compile_options(nitrosim PRIVATE /W4)
else()
  target_compile_options(nitrosim PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(nitrosim_cli src/main.cpp)
target_link_libraries(nitrosim_cli PRIVATE nitrosim)

add_executable(nitrosim_tests
  tests/test_interrupt.cpp
  tests/test_main.cpp
  tests/test_mmio.cpp
  tests/test_scheduler.cpp
  tests/test_vfio.cpp
)
target_link_libraries(nitrosim_tests PRIVATE nitrosim)

enable_testing()
add_test(NAME nitrosim_tests COMMAND nitrosim_tests)
