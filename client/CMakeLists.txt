cmake_minimum_required(VERSION 3.16)
project(client)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt6_standard_project_setup()
include_directories(${CMAKE_SOURCE_DIR}/includes)


set(SOURCES
    src/mainwindow.cpp
    src/main.cpp
)

set(HEADERS
    includes/mainwindow.h
)

add_executable(client ${SOURCES} ${HEADERS})
target_link_libraries(client Qt6::Core Qt6::Widgets)

set_property(TARGET client PROPERTY AUTOMOC ON)
set_property(TARGET client PROPERTY AUTOUIC ON)