cmake_minimum_required(VERSION 3.14)
project(CPC-Template VERSION 4.0.0 LANGUAGES CXX)

add_library(CPC-Template INTERFACE)
add_library(CPC::Template ALIAS CPC-Template)
set_target_properties(CPC-Template PROPERTIES EXPORT_NAME Template)

target_include_directories(CPC-Template INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(CPC-Template INTERFACE cxx_std_17)

option(CPC_BUILD_TESTS "Build CPC-Template tests" ON)
if(CPC_BUILD_TESTS)
    enable_testing()
    add_executable(cpc_dsu_test tests/dsu_test.cpp)
    target_link_libraries(cpc_dsu_test PRIVATE CPC::Template)
    add_test(NAME cpc_dsu_test COMMAND cpc_dsu_test)
endif()

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CPC_CMAKE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/CPCTemplate)

configure_package_config_file(
    cmake/CPCTemplateConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CPCTemplateConfig.cmake
    INSTALL_DESTINATION ${CPC_CMAKE_INSTALL_DIR}
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/CPCTemplateConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS CPC-Template EXPORT CPCTemplateTargets)
install(EXPORT CPCTemplateTargets
    NAMESPACE CPC::
    DESTINATION ${CPC_CMAKE_INSTALL_DIR}
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/CPCTemplateConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CPCTemplateConfigVersion.cmake
    DESTINATION ${CPC_CMAKE_INSTALL_DIR}
)
