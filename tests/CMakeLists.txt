add_executable(stefan_tests
  test_main.cpp
  test_smoke.cpp
)

target_link_libraries(stefan_tests PRIVATE stefan_core)
target_include_directories(stefan_tests PRIVATE ${CMAKE_SOURCE_DIR}/external/doctest)

add_test(NAME stefan_tests COMMAND stefan_tests)
