find_package(Qt5 COMPONENTS Qml)

add_executable(test test.cc qml.qrc)
target_link_libraries(test ${PROJECT_NAME} Qt5::Widgets Qt5::Qml)
