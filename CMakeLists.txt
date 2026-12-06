cmake_minimum_required(VERSION 4.3)
project(SoftwareRasterizerFromFirstPrinciple)

set(CMAKE_CXX_STANDARD 20)

add_executable(SoftwareRasterizerFromFirstPrinciple
        main.cpp
        Mesh.cpp
        Mesh.hh
        Math.hh
        Window.cpp
        Window.hh
        Camera.cpp
        Camera.hh
        Object.cpp
        Object.hh
        Timer.cpp
        Timer.hh
        Renderer.cpp
        Renderer.hh
        Scene.cpp
        Scene.hh
        Input.cpp
        Input.hh
        Keys.hh)

if(MINGW)
    target_link_options(SoftwareRasterizerFromFirstPrinciple PRIVATE
            -static-libgcc
            -static-libstdc++
    )
endif()

if(MINGW)
    get_filename_component(MINGW_BIN
            "${CMAKE_CXX_COMPILER}" DIRECTORY)

    add_custom_command(
            TARGET SoftwareRasterizerFromFirstPrinciple
            POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${MINGW_BIN}/libwinpthread-1.dll"
            "$<TARGET_FILE_DIR:SoftwareRasterizerFromFirstPrinciple>"
    )
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(X11 REQUIRED)
    target_link_libraries(
            SoftwareRasterizerFromFirstPrinciple
            PRIVATE X11::X11
    )
endif()

if(WIN32)
    target_sources(SoftwareRasterizerFromFirstPrinciple
            PRIVATE WindowWin32.cpp)
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_sources(SoftwareRasterizerFromFirstPrinciple
            PRIVATE WindowLinux.cpp)
else()
    message(FATAL_ERROR "Unsupported platform")
endif()


add_executable(Tests
        test.cpp)


configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/Cube.obj"
        "${CMAKE_CURRENT_BINARY_DIR}/Cube.obj"
        COPYONLY
)