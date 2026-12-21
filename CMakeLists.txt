cmake_minimum_required(VERSION 3.25)
project(BusScope LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Gui)
qt_standard_project_setup()

add_subdirectory(src)
