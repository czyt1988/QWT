cmake_minimum_required(VERSION 3.10)
SET(VERSION_SHORT 0.1)
SET(QWT_TEST_NAME simd_test)
project(${QWT_TEST_NAME} VERSION ${VERSION_SHORT})
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} 5.8 COMPONENTS Core Gui Widgets Test REQUIRED)

file(GLOB TEST_HEADER_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.h")
file(GLOB TEST_SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_executable(${QWT_TEST_NAME}
    ${TEST_HEADER_FILES}
    ${TEST_SOURCE_FILES}
)

if(NOT TARGET qwt::plot)
    find_package(qwt REQUIRED)
endif()

target_link_libraries(${QWT_TEST_NAME} PUBLIC
    qwt::plot
    Qt${QT_VERSION_MAJOR}::Test
)

if(QWT_SIMD_X86)
    target_compile_definitions(${QWT_TEST_NAME} PRIVATE QWT_SIMD_X86=1)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # The scalar reference expressions must round like the non-contracted kernels.
    target_compile_options(${QWT_TEST_NAME} PRIVATE -ffp-contract=off)
endif()

set_target_properties(${QWT_TEST_NAME} PROPERTIES
    AUTOMOC ON
    AUTORCC ON
    AUTOUIC ON
    WIN32_EXECUTABLE FALSE
    CXX_EXTENSIONS OFF
    DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX}
    EXPORT_NAME ${QWT_TEST_NAME}
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

enable_testing()
add_test(NAME simd_test_auto COMMAND ${QWT_TEST_NAME})
add_test(NAME simd_test_scalar COMMAND ${QWT_TEST_NAME})
set_tests_properties(simd_test_scalar PROPERTIES ENVIRONMENT "QWT_SIMD_LEVEL=scalar")
add_test(NAME simd_test_sse42 COMMAND ${QWT_TEST_NAME})
set_tests_properties(simd_test_sse42 PROPERTIES ENVIRONMENT "QWT_SIMD_LEVEL=sse42")
add_test(NAME simd_test_avx2 COMMAND ${QWT_TEST_NAME})
set_tests_properties(simd_test_avx2 PROPERTIES ENVIRONMENT "QWT_SIMD_LEVEL=avx2")

install(TARGETS ${QWT_TEST_NAME}
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION bin
    ARCHIVE DESTINATION lib
)
