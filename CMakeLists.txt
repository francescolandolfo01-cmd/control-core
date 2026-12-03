cmake_minimum_required(VERSION 3.22)           # versione minima di CMake richiesta
project(control_core VERSION 0.1.0 LANGUAGES CXX)   # nome del progetto, linguaggio C++
find_package(Eigen3 3.4 REQUIRED NO_MODULE)
option(CONTROL_CORE_SANITIZE "ASan + UBSan per test e benchmark" OFF)
if(CONTROL_CORE_SANITIZE)
  add_compile_options(-fsanitize=address,undefined  -fno-sanitize-recover=all -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined)
endif()

# La libreria: per ora solo header, quindi INTERFACE (niente da compilare)
add_library(control_core INTERFACE)
target_include_directories(control_core INTERFACE include)   # dove stanno gli header
target_compile_features(control_core INTERFACE cxx_std_17)   # chi la usa compila in C++17
target_link_libraries(control_core INTERFACE Eigen3::Eigen)

# I test, attivi di default
include(CTest)
if(BUILD_TESTING)
  include(FetchContent)                        # scarica GoogleTest alla configurazione
  FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip)
  FetchContent_MakeAvailable(googletest)

  add_executable(test_smoke tests/test_smoke.cpp)            # un eseguibile di test
  target_link_libraries(test_smoke PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_smoke PRIVATE -Wall -Wextra -Wpedantic -Werror)  # warning = errore
  include(GoogleTest)
  gtest_discover_tests(test_smoke)             # registra ogni TEST() con ctest
  add_executable(test_first_order_zoh tests/test_first_order_zoh.cpp)            # un eseguibile di test
  target_link_libraries(test_first_order_zoh PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_first_order_zoh PRIVATE -Wall -Wextra -Wpedantic -Werror)  # warning = errore
  gtest_discover_tests(test_first_order_zoh)             # registra ogni TEST() con ctest
  add_executable(test_state_space tests/test_state_space.cpp)
  target_link_libraries(test_state_space PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_state_space PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_state_space)
  add_executable(test_rk4 tests/test_rk4.cpp)
  target_link_libraries(test_rk4 PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_rk4 PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_rk4)
  add_executable(test_cart_pole tests/test_cart_pole.cpp)
  target_link_libraries(test_cart_pole PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_cart_pole PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_cart_pole)
  add_executable(test_dlqr tests/test_dlqr.cpp)
  target_link_libraries(test_dlqr PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_dlqr PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_dlqr)
  add_executable(test_kalman tests/test_kalman.cpp)
  target_link_libraries(test_kalman PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_kalman PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_kalman)
  add_executable(test_leso tests/test_leso.cpp)
  target_link_libraries(test_leso PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_leso PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_leso)
  add_executable(test_mpc_condensed tests/test_mpc_condensed.cpp)
  target_link_libraries(test_mpc_condensed PRIVATE control_core GTest::gtest_main)
  target_compile_options(test_mpc_condensed PRIVATE -Wall -Wextra -Wpedantic -Werror)
  gtest_discover_tests(test_mpc_condensed)
  option(CONTROL_CORE_WITH_OSQP "MPC con vincoli via OSQP" OFF)
  if(CONTROL_CORE_WITH_OSQP)
    find_package(osqp REQUIRED)
    add_executable(test_mpc_osqp tests/test_mpc_osqp.cpp)
    target_link_libraries(test_mpc_osqp PRIVATE control_core osqp::osqpstatic GTest::gtest_main)
    # target_link_libraries: PRIVATE control_core, il target del punto 1, GTest::gtest_main
    # target_compile_options: come test_mpc_condensed
    target_compile_options(test_mpc_osqp PRIVATE -Wall -Wextra -Wpedantic -Werror)
    gtest_discover_tests(test_mpc_osqp)
    add_executable(bench_mpc_osqp bench/bench_mpc_osqp.cpp)
    target_link_libraries(bench_mpc_osqp PRIVATE control_core osqp::osqpstatic)
    target_compile_options(bench_mpc_osqp PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()


option(CONTROL_CORE_BUILD_PYTHON "Modulo Python _cc con pybind11" OFF)
if(CONTROL_CORE_BUILD_PYTHON)
  find_package(Python 3.10 REQUIRED COMPONENTS Interpreter Development.Module)
  find_package(pybind11 CONFIG REQUIRED)
  # pybind11_add_module: target _cc, sorgente python/bindings/bind_dlqr.cpp
  pybind11_add_module(_cc python/bindings/bind_dlqr.cpp)
  # target_link_libraries: _cc PRIVATE control_core
  target_link_libraries(_cc PRIVATE control_core)
  set_target_properties(_cc PROPERTIES LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/python/ccref)
endif()
