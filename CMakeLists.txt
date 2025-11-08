# CMakeList.txt : CMake project for IidaRenderer, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("IidaRenderer")

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find required packages
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(FFMPEG REQUIRED)

# Library target (without sketch.cpp)
add_library(IidaRendererLib STATIC
    "IidaRenderer.cpp" 
    "IidaRenderer.h" 
    "lib/shapes.cpp"
    "lib/shapes.hpp"
    "lib/shader_utils.cpp"
    "lib/shader_utils.hpp"
    "lib/MathUtils.cpp"
    "lib/Scheduler.cpp"
)

target_link_libraries(IidaRendererLib PRIVATE glfw glad::glad ${FFMPEG_LIBRARIES})

# Executable that uses the library
add_executable(IidaRenderer "sketch.cpp")
target_link_libraries(IidaRenderer PRIVATE IidaRendererLib)

# Link FFmpeg libraries
if(FFMPEG_FOUND)
    target_include_directories(IidaRenderer PRIVATE ${FFMPEG_INCLUDE_DIRS})
    target_link_directories(IidaRenderer PRIVATE ${FFMPEG_LIBRARY_DIRS})
    target_link_libraries(IidaRenderer PRIVATE ${FFMPEG_LIBRARIES})
endif()

# Copy shaders directory to build directory
add_custom_command(TARGET IidaRenderer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/shaders
        $<TARGET_FILE_DIR:IidaRenderer>/shaders
    COMMENT "Copying shaders to build directory"
)

# TODO: Add tests and install targets if needed.
