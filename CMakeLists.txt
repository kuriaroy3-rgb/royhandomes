cmake_minimum_required(VERSION 3.20)
project(NativeBrowser VERSION 1.0.0 LANGUAGES CXX C)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INC_DIR ${CMAKE_SOURCE_DIR}/include)
include_directories(${INC_DIR})

set(CORE_SOURCES ${SRC_DIR}/managers/TabManager.cpp)

if(WIN32)
    set(CEF_ROOT "${CMAKE_SOURCE_DIR}/third_party/cef" CACHE PATH "Path to CEF binary distribution")
    find_package(CEF REQUIRED PATHS ${CEF_ROOT} NO_DEFAULT_PATH)
    
    set(PLATFORM_SOURCES
        ${SRC_DIR}/platform/windows/CefAppImpl.cpp
        ${SRC_DIR}/main_windows.cpp
    )
    
    add_executable(${PROJECT_NAME} WIN32 ${CORE_SOURCES} ${PLATFORM_SOURCES})
    target_link_libraries(${PROJECT_NAME} PRIVATE libcef_dll_wrapper ${CEF_STANDARD_LIBS})
    target_compile_definitions(${PROJECT_NAME} PRIVATE ${CEF_COMPILER_DEFINES})
endif()
