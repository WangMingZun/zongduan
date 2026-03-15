cmake_minimum_required(VERSION 3.26)

enable_testing()

add_executable(test_logger tests/test_logger.cpp)
target_link_libraries(test_logger GTest::gtest_main)
add_test(NAME LoggerTest COMMAND test_logger)

add_executable(test_database tests/test_database.cpp)
target_link_libraries(test_database GTest::gtest_main)
add_test(NAME DatabaseTest COMMAND test_database)

add_executable(test_llm tests/test_llm.cpp)
target_link_libraries(test_llm GTest::gtest_main)
add_test(NAME LLMTest COMMAND test_llm)
