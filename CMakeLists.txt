cmake_minimum_required(VERSION 3.14)
project(CPL VERSION 4.0.0 LANGUAGES CXX)

add_library(CPL INTERFACE)
add_library(CPL::Library ALIAS CPL)
set_target_properties(CPL PROPERTIES EXPORT_NAME Library)

target_include_directories(CPL INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(CPL INTERFACE cxx_std_17)

option(CPL_BUILD_TESTS "Build CPL tests" ON)
if(CPL_BUILD_TESTS)
    enable_testing()
    add_executable(cpl_dsu_test tests/dsu_test.cpp)
    target_link_libraries(cpl_dsu_test PRIVATE CPL::Library)
    add_test(NAME cpl_dsu_test COMMAND cpl_dsu_test)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CPL_CMAKE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/CPL)

configure_package_config_file(
    cmake/CPLConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CPLConfig.cmake
    INSTALL_DESTINATION ${CPL_CMAKE_INSTALL_DIR}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/CPLConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS CPL EXPORT CPLTargets)
install(EXPORT CPLTargets
    NAMESPACE CPL::
    DESTINATION ${CPL_CMAKE_INSTALL_DIR}
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/CPLConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CPLConfigVersion.cmake
    DESTINATION ${CPL_CMAKE_INSTALL_DIR}
)
