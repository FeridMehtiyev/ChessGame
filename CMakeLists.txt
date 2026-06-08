cmake_minimum_required(VERSION 3.15)

# This is the "Magic Fix" for Raylib 5.0 on modern CMake
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW) 
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

project(TerminalChess)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)

# This prevents Raylib from building extra stuff you don't need
# Crucial: This tells Raylib to stop being so picky about CMake versions
set(RAYLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(raylib)
# ----------------------------------

# Grab all your C++ files
file(GLOB SOURCES "*.cpp")
file(GLOB HEADERS "*.h" "*.hpp")

# Build the game
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS}   "GraphicRenderer.h" "GraphicRenderer.cpp" "GameTest.cpp")

# Apply your Windows Networking Macros globally
target_compile_definitions(${PROJECT_NAME} PRIVATE 
    WIN32_LEAN_AND_MEAN 
    NOMINMAX
)

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

# Link Raylib and Windows HTTP
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE raylib winhttp)
else()
    # Just in case your friends are on Mac/Linux!
    target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
endif()

# Automatically copy the assets folder to wherever the .exe is being built!
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

if(WIN32)
    set(STOCKFISH_NAME "stockfish.exe")
else()
    set(STOCKFISH_NAME "stockfish")
endif()

# Automated copy rule
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${STOCKFISH_NAME}")
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        "${CMAKE_CURRENT_SOURCE_DIR}/${STOCKFISH_NAME}"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${STOCKFISH_NAME}"
        COMMENT "Copying Stockfish engine (${STOCKFISH_NAME}) to build directory..."
    )
else()
    message(WARNING "${STOCKFISH_NAME} not found in source directory!")
endif()