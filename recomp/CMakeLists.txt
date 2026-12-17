cmake_minimum_required(VERSION 3.20)
project(acnl_recomp LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

# Shared reverse-engineered binary structs and symbol declarations
set(ACNL_TYPES_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../types")

add_library(acnl_hle_3ds INTERFACE)
target_include_directories(acnl_hle_3ds INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/hle_3ds"
)

add_library(acnl_nw INTERFACE)
target_include_directories(acnl_nw INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/nw"
)
target_link_libraries(acnl_nw INTERFACE acnl_hle_3ds)

add_library(acnl_game INTERFACE)
target_include_directories(acnl_game INTERFACE
    "${CMAKE_CURRENT_SOURCE_DIR}/game"
    "${ACNL_TYPES_DIR}"
)
target_link_libraries(acnl_game INTERFACE acnl_nw acnl_hle_3ds)

add_executable(acnl_recomp
    game/main.cpp
)
target_link_libraries(acnl_recomp PRIVATE acnl_game)

add_executable(render_test
    tests/render_test/render_test.cpp
)
target_include_directories(render_test PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../tools/asset_extractor"
)
target_link_libraries(render_test PRIVATE acnl_nw acnl_hle_3ds opengl32 gdi32)
