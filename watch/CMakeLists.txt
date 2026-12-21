cmake_minimum_required(VERSION 3.16)
project(watchcord LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Quick Network)

add_executable(watchcord
    src/ui_main.cpp
    src/ui_bridge.h
    src/resources.qrc
)

target_link_libraries(watchcord PRIVATE 
    Qt6::Core 
    Qt6::Gui 
    Qt6::Quick 
    Qt6::Network
)

install(TARGETS watchcord RUNTIME DESTINATION bin)
install(FILES watchcord.desktop DESTINATION share/applications)
""",repo:
