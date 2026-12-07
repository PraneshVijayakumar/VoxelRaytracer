# Set the minimum version of CMake that is required
cmake_minimum_required(VERSION 3.28)

# Set the name of the project
project(Forge)

# Set the C++ language standard
set(CMAKE_CXX_STANDARD 23)

# Make the C++ language standard requirement mandatory
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable the use of compiler-specific C++ language extensions
set(CMAKE_CXX_EXTENSIONS OFF)

# If Microsoft Visual C++ is the compiler used
if(MSVC)
    # Tell the compiler to treat source files as UTF-8
    add_compile_options(/utf-8)
endif()

# Create the Core library
block()
    add_library(CoreLibrary)

    file(GLOB_RECURSE
        CoreLibraryCppModuleFiles
        RELATIVE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/Core/Source/*.cppm)

    target_sources(CoreLibrary PRIVATE FILE_SET CXX_MODULES FILES ${CoreLibraryCppModuleFiles})
endblock()

# Create the Platform library
block()
    add_library(PlatformLibrary)

    file(GLOB_RECURSE
        PlatformLibraryCppModuleFiles
        RELATIVE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/Platform/Source/*.cppm)

    target_sources(PlatformLibrary PRIVATE FILE_SET CXX_MODULES FILES ${PlatformLibraryCppModuleFiles})

    target_include_directories(PlatformLibrary
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/SDL3/include)

    target_link_libraries(PlatformLibrary
        PRIVATE
        CoreLibrary
        "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/SDL3/lib/Windows/SDL3.lib")
endblock()

# Create the GPUController library
block()
    add_library(GPUControllerLibrary)

    file(GLOB_RECURSE
        GPUControllerLibraryCppModuleFiles
        RELATIVE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/GPUController/Source/*.cppm)

    target_sources(GPUControllerLibrary PRIVATE FILE_SET CXX_MODULES FILES ${GPUControllerLibraryCppModuleFiles})

    target_include_directories(GPUControllerLibrary
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/OpenCL/include
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/GPUController/Source)

    target_link_libraries(GPUControllerLibrary
        PRIVATE
        CoreLibrary
        PlatformLibrary
        "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/OpenCL/lib/OpenCL.lib")
endblock()

# Create the Engine library
block()
    add_library(EngineLibrary)

    file(GLOB_RECURSE
        EngineLibraryCppModuleFiles
        RELATIVE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/Engine/Source/*.cppm)

    target_sources(EngineLibrary PRIVATE FILE_SET CXX_MODULES FILES ${EngineLibraryCppModuleFiles})

    target_include_directories(EngineLibrary
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/OpenCL/include
        ${CMAKE_CURRENT_SOURCE_DIR}/Libraries/GPUController/Source)

    target_link_libraries(EngineLibrary
        PRIVATE
        CoreLibrary
        PlatformLibrary
        GPUControllerLibrary)
endblock()

# Create the Game executable
block()
    add_executable(GameExecutable)

    file(GLOB_RECURSE
        GameExecutableCppSourceFiles
        RELATIVE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/Executables/Game/Source/*.cpp)

    target_sources(GameExecutable PRIVATE ${GameExecutableCppSourceFiles})

    target_link_libraries(GameExecutable
        PRIVATE
        CoreLibrary
        PlatformLibrary
        EngineLibrary)

    # Copy the SDL3 DLL to the executable directory
    # TODO: This should only be performed on Windows
    add_custom_command(
        TARGET GameExecutable
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${CMAKE_CURRENT_SOURCE_DIR}/ThirdParty/SDL3/DLL/SDL3.dll" "$<TARGET_FILE_DIR:GameExecutable>")

    add_custom_command(
        TARGET GameExecutable
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/Assets" "$<TARGET_FILE_DIR:GameExecutable>/Assets")

    add_custom_command(
        TARGET GameExecutable
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/Assets" "${CMAKE_CURRENT_BINARY_DIR}/Assets")
endblock()