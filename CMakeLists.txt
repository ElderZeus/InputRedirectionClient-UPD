cmake_minimum_required(VERSION 3.16)

project(InputRedirectionClient-Qt VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network)
find_package(SDL2 REQUIRED)

if(WIN32)
    set(APP_TYPE WIN32) # GUI subsystem: no console window on Windows
endif()

add_executable(InputRedirectionClient ${APP_TYPE}
    src/main.cpp
    src/protocol.cpp
    src/settings.cpp
    src/inputmanager.cpp
    src/widget.cpp
    src/touchscreen.cpp
    src/remapconfig.cpp
)

target_include_directories(InputRedirectionClient PRIVATE src)

target_link_libraries(InputRedirectionClient PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Network
    SDL2::SDL2
)