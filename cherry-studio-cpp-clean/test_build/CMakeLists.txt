cmake_minimum_required(VERSION 3.26)
project(TestSkillBasic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Windows SDK
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0A00)
    add_definitions(-DWINVER=0x0A00)
endif()

# Find packages
find_package(nlohmann_json CONFIG REQUIRED)

# 编译器选项
if(MSVC)
    add_compile_options(/W4 /WX /permissive- /sdl /utf-8 /Zc:__cplusplus)
endif()

# 包含目录
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/../src)

# 源文件
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../test_skill_basic.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/infrastructure/Logger.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/infrastructure/Utils.cpp
)

# 创建可执行文件
add_executable(test_skill_basic ${SOURCES})

# 链接库
target_link_libraries(test_skill_basic PRIVATE 
    nlohmann_json::nlohmann_json
)

# 输出目录
set_target_properties(test_skill_basic PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}
)
