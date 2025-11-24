find_package(GTest CONFIG REQUIRED)
include(GoogleTest)

set(TEST_SOURCES
    ../src/Node.cpp
    ../src/Parser.cpp
    ../src/Yml.cpp
)

add_library(ymlparser_lib STATIC ${TEST_SOURCES})
target_include_directories(ymlparser_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set(TEST_FILES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Arrays.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Coverage.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/EdgeCase.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ErrorHandling.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Limits.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Performance.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Structure.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Types.cpp
)


foreach(TEST_FILE ${TEST_FILES})
    get_filename_component(TEST_NAME ${TEST_FILE} NAME_WE)

    add_executable(${TEST_NAME} ${TEST_FILE})
    target_link_libraries(${TEST_NAME} PRIVATE
        ymlparser_lib
        GTest::gtest
        GTest::gtest_main
    )

    gtest_discover_tests(${TEST_NAME})
endforeach()
