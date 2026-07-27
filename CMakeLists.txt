cmake_minimum_required(VERSION 3.16)

project(singleton_app VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(QT NAMES Qt5 Qt6 COMPONENTS Widgets Network REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Widgets Network REQUIRED)

add_library(${PROJECT_NAME} STATIC
  src/singleton_app.cc include/singleton_app/singleton_app.h)

target_include_directories(${PROJECT_NAME} PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)
target_link_libraries(${PROJECT_NAME} Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Network)

# --- 安装规则 ---
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# 为目标创建别名，方便外部通过 singleton_app::singleton_app 引用
add_library(singleton_app::singleton_app ALIAS ${PROJECT_NAME})

install(TARGETS ${PROJECT_NAME}
  EXPORT singleton_appTargets
  ARCHIVE  DESTINATION ${CMAKE_INSTALL_LIBDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  FILES_MATCHING PATTERN "*.h"
)

install(EXPORT singleton_appTargets
  FILE singleton_appTargets.cmake
  NAMESPACE singleton_app::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/singleton_app
)

configure_package_config_file(
  cmake/singleton_appConfig.cmake.in
  "${CMAKE_CURRENT_BINARY_DIR}/singleton_appConfig.cmake"
  INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/singleton_app
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/singleton_appConfigVersion.cmake"
  VERSION ${PROJECT_VERSION}
  COMPATIBILITY AnyNewerVersion
)

install(FILES
  "${CMAKE_CURRENT_BINARY_DIR}/singleton_appConfig.cmake"
  "${CMAKE_CURRENT_BINARY_DIR}/singleton_appConfigVersion.cmake"
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/singleton_app
)

add_subdirectory(test)
