find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Qml)

add_executable(test test.cc qml.qrc)
target_link_libraries(test ${PROJECT_NAME} Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Qml)
