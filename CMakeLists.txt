cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(BitonicSortOnGPU)

# ===================================

# Set default build type to Release if not specified
if (NOT CMAKE_BUILD_TYPE AND CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Setting build type to 'Release' as none was specified.")
  # Set the possible values of build type for cmake-gui
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# ===================================

add_library(my_project_includes INTERFACE)
target_include_directories(my_project_includes INTERFACE
  ${CMAKE_SOURCE_DIR}/include
  ${CMAKE_SOURCE_DIR}/include/solutions
)

# ===================================

# 1. Сначала генерируем config файл
include(CMakePackageConfigHelpers)
configure_package_config_file(
  3rdPartyModules/LoggerLib/cmake/my_loglibConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/my_loglibTargets.cmake
  INSTALL_DESTINATION lib/cmake/my_loglib
)

# 2. Указываем КОНКРЕТНЫЙ путь к файлу
set(my_loglib_DIR "${CMAKE_CURRENT_BINARY_DIR}")

# 3. Добавляем subdirectory
add_subdirectory(3rdPartyModules/LoggerLib)

# ===================================

# ===================================

add_subdirectory(source/usecase)
