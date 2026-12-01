cmake_minimum_required(VERSION 3.10)
project(TableViewFooter)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets Core)

set(SOURCES
    main.cpp
    MainWindow.cpp
    models/TableModel.cpp
    widgets/TableViewWithFooter.cpp
    widgets/TableFooterWidget.cpp
)

set(HEADERS
    MainWindow.h
    models/TableModel.h
    widgets/TableViewWithFooter.h
    widgets/TableFooterWidget.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_link_libraries(${PROJECT_NAME}
    Qt5::Widgets
    Qt5::Core
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)