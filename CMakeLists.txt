# cmake_minimum_required(VERSION 3.20)
# project(Lab3_PartialOrder LANGUAGES CXX)

# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)
# set(CMAKE_CXX_EXTENSIONS OFF)

# add_library(seq_lib INTERFACE)
# target_include_directories(seq_lib INTERFACE
#     ${CMAKE_CURRENT_SOURCE_DIR}/external/Sequence/include
#     ${CMAKE_CURRENT_SOURCE_DIR}/external/Sequence/library/include
# )

# add_library(lab3_core INTERFACE)
# target_include_directories(lab3_core INTERFACE
#     ${CMAKE_CURRENT_SOURCE_DIR}/include
# )
# target_link_libraries(lab3_core INTERFACE seq_lib)

# add_executable(lab3_console src/Benchmark.cpp)
# target_link_libraries(lab3_console PRIVATE lab3_core)

# option(LAB3_BUILD_TESTS "Build tests" ON)
# if (LAB3_BUILD_TESTS)
#     enable_testing()
#     add_subdirectory(tests)
# endif()

# option(LAB3_BUILD_UI "Build Qt UI" OFF)
# if (LAB3_BUILD_UI)
#     find_package(Qt6 REQUIRED COMPONENTS Widgets)
#     qt_standard_project_setup()

#     qt_add_executable(lab3_ui
#         src/main_qt.cpp
#         ui/MainWindow.cpp
#         ui/MainWindow.hpp     
#         ui/GraphView.cpp
#         ui/GraphView.hpp         
#         ui/GraphModel.hpp        
#     )
#     target_include_directories(lab3_ui PRIVATE
#         ${CMAKE_CURRENT_SOURCE_DIR}/ui
#     )
#     target_link_libraries(lab3_ui PRIVATE lab3_core Qt6::Widgets)
# endif()


cmake_minimum_required(VERSION 3.20)

project(Lab3_PartialOrder LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# Sequence library

add_library(seq_lib INTERFACE)

target_include_directories(seq_lib INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/external/Sequence/include
    ${CMAKE_CURRENT_SOURCE_DIR}/external/Sequence/library/include
)


# Core library

add_library(lab3_core INTERFACE)

target_include_directories(lab3_core INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(lab3_core INTERFACE
    seq_lib
)


# Console application

add_executable(lab3_console
    src/Benchmark.cpp
)

target_link_libraries(lab3_console PRIVATE
    lab3_core
)


# Tests

option(LAB3_BUILD_TESTS "Build tests" ON)

if (LAB3_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()


# Qt application

option(LAB3_BUILD_UI "Build Qt UI" ON)

if (LAB3_BUILD_UI)

    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    qt_standard_project_setup()

    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTORCC ON)
    set(CMAKE_AUTOUIC ON)

    qt_add_executable(lab3_ui
        ui/main.cpp

        ui/MainWindow.hpp
        ui/MainWindow.cpp

        ui/GraphView.hpp
        ui/GraphView.cpp

        ui/QtGraphModel.hpp

        ui/TaskItem.hpp
        ui/TaskItem.cpp

        ui/TaskDialog.hpp
        ui/TaskDialog.cpp

        ui/resources.qrc
    )

    target_include_directories(lab3_ui PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/ui
    )

    target_link_libraries(lab3_ui PRIVATE
        lab3_core
        Qt6::Widgets
    )

endif()