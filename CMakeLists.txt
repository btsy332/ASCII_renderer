cmake_minimum_required(VERSION 4.0)
project(projekat)

set(CMAKE_CXX_STANDARD 20)

# Force MSVC to use static runtime (/MT, /MTd)
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

find_package(OpenCV CONFIG REQUIRED)

add_executable(projekat main.cpp
        Frame.h
        Video.h
        Renderer.h
        GreyscaleRenderer.h
        RGBAsciiRenderer.h)
target_link_libraries(projekat PRIVATE ${OpenCV_LIBS})