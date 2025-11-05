cmake_minimum_required(VERSION 4.0)
project(desk_pos_test)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


find_package(Qt6 COMPONENTS
        Core
        Gui
        Widgets
        WebEngineWidgets
        WebEngineCore
        REQUIRED)

qt6_wrap_cpp(MOC_SOURCES main.cpp)
add_executable(desk_pos_test main.cpp
)
target_link_libraries(desk_pos_test
        Qt::Core
        Qt::Gui
        Qt::Widgets
        Qt::WebEngineWidgets
        Qt::WebEngineCore
)

