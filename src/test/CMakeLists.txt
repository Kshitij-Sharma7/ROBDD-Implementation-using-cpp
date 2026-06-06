# Test executable
add_executable(test_runner
    main_test.cpp
    test_manager.cpp
    test_comprehensive.cpp
    test_reachability.cpp  # ADD THIS NEW FILE
)

target_link_libraries(test_runner
    PRIVATE
        manager
        gtest
        gtest_main
)

target_include_directories(test_runner PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_test(NAME vdscp13_tests COMMAND test_runner)