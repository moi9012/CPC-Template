cmake_minimum_required(VERSION 3.14)
project(CPCL VERSION 4.0.0 LANGUAGES CXX)

add_library(CPCL INTERFACE)
add_library(CPCL::CPCL ALIAS CPCL)
set_target_properties(CPCL PROPERTIES EXPORT_NAME CPCL)

target_include_directories(CPCL INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(CPCL INTERFACE cxx_std_17)

option(CPCL_BUILD_TESTS "Build CPCL tests" ON)
if(CPCL_BUILD_TESTS)
    enable_testing()
    find_package(Python3 COMPONENTS Interpreter REQUIRED)

    # Assertion-based unit tests.
    add_executable(cpcl_dsu_test tests/dsu_test.cpp)
    target_link_libraries(cpcl_dsu_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_dsu_unit_test COMMAND cpcl_dsu_test)

    # Input/output tests against checked-in test data.
    add_executable(cpcl_dsu_runner tests/dsu_runner.cpp)
    target_link_libraries(cpcl_dsu_runner PRIVATE CPCL::CPCL)
    add_test(
        NAME cpcl_dsu_io_test
        COMMAND ${Python3_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dsu_runner>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data
    )
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(CPCL_CMAKE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/CPCL)

configure_package_config_file(
    cmake/CPCLConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfig.cmake
    INSTALL_DESTINATION ${CPCL_CMAKE_INSTALL_DIR}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS CPCL EXPORT CPCLTargets)
install(EXPORT CPCLTargets NAMESPACE CPCL:: DESTINATION ${CPCL_CMAKE_INSTALL_DIR})
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfigVersion.cmake
    DESTINATION ${CPCL_CMAKE_INSTALL_DIR}
)
