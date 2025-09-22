cmake_minimum_required(VERSION 3.20)
project(PhotoNestV2 LANGUAGES CXX)

# Use C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# vcpkg toolchain
if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE "C:/Users/Vasilis/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

# Qt6 path for MSVC
set(Qt6_DIR "F:/Qt/6.9.1/msvc2022_64/lib/cmake/Qt6")
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# Exiv2 via vcpkg
include_directories("C:/Users/Vasilis/vcpkg/installed/x64-windows/include")
link_directories("C:/Users/Vasilis/vcpkg/installed/x64-windows/lib")

# List all sources and headers
set(SOURCES
    main.cpp
    x_mainwindow.cpp
    x_photoview.cpp
    x_photomodel.cpp
    x_photodelegate.cpp
    x_photoproxymodel.cpp
    x_threadpool.cpp
    x_eventloop.cpp
)

set(HEADERS
    x_mainwindow.h
    x_photoview.h
    x_photomodel.h
    x_photodelegate.h
    x_photoproxymodel.h
    x_details.h
    x_threadpool.h
    x_eventloop.h
    x_task.h
)

# Add executable
add_executable(PhotoNestV2
    ${SOURCES}
    ${HEADERS}   # optional, mainly for IDE visibility
)

# Link Qt6 and Exiv2
target_link_libraries(PhotoNestV2 PRIVATE exiv2)

if(TARGET Exiv2::exiv2)
    target_link_libraries(PhotoNestV2 PRIVATE Qt6::Widgets Exiv2::exiv2)
else()
    target_include_directories(PhotoNestV2 PRIVATE ${Exiv2_INCLUDE_DIRS})
    target_link_libraries(PhotoNestV2 PRIVATE Qt6::Widgets ${Exiv2_LIBRARIES})
endif()

# Enable automatic MOC, UIC, and RCC (Qt)
set_target_properties(PhotoNestV2 PROPERTIES
    AUTOMOC ON
    AUTOUIC ON
    AUTORCC ON
)
