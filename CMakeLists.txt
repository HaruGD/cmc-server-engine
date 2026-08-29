cmake_minimum_required(VERSION 3.25)

# ============================================================
# MSVC Debug Information
# ============================================================

if(POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)

    set(
        CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>"
    )
endif()


# ============================================================
# Project
# ============================================================

project(
    "CMC Server Engine"
    VERSION 0.1.0
    LANGUAGES CXX
)


# ============================================================
# C++ Standard
# ============================================================

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# ============================================================
# Dependencies
# ============================================================

find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

# chenjunfu2-nbt-cpp
# Header-only library
find_path(
    CHENJUNFU2_NBT_CPP_INCLUDE_DIRS
    "nbt_cpp/Compiler_Define.h"
    REQUIRED
)


# ============================================================
# Sources
# ============================================================

file(
    GLOB_RECURSE
    SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)


# ============================================================
# Executable
# ============================================================

add_executable(
    CMC_Server_Engine
    ${SOURCES}
 "src/World/Chunk/ChunkLoadWorker/ChunkLoadWorker.cpp" "src/World/Chunk/ChunkSaveWorker/ChunkSaveWorker.cpp" "src/World/Chunk/ChunkSnapshotGenerator/ChunkSnapshotGenerator.cpp" "src/World/Chunk/ChunkSendWorker/ChunkSendWorker.cpp" "src/Entity/EntityManager/EntityManager.cpp")


# ============================================================
# Include Directories
# ============================================================

target_include_directories(
    CMC_Server_Engine
    PRIVATE

    "${CMAKE_CURRENT_SOURCE_DIR}/src"

    ${CHENJUNFU2_NBT_CPP_INCLUDE_DIRS}
)


# ============================================================
# Libraries
# ============================================================

target_link_libraries(
    CMC_Server_Engine
    PRIVATE

    nlohmann_json::nlohmann_json
    asio::asio
)


# ============================================================
# MSVC Options
# ============================================================

if(MSVC)

    # chenjunfu2-nbt-cpp의 __VA_OPT__ 등을 위해
    # MSVC 표준 준수 전처리기 사용
    target_compile_options(
        CMC_Server_Engine
        PRIVATE

        /Zc:preprocessor
    )

endif()
