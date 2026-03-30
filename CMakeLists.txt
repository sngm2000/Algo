cmake_minimum_required(VERSION 3.16)
project(AlgoVisualizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ── Sources ──────────────────────────────────────────────────────────────────
file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(AlgoVisualizer ${SOURCES})

target_include_directories(AlgoVisualizer PRIVATE src)

# ── SFML ─────────────────────────────────────────────────────────────────────
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
target_link_libraries(AlgoVisualizer
    sfml-graphics
    sfml-window
    sfml-system
)

# ── ImGui-SFML ───────────────────────────────────────────────────────────────
# Option A: using vcpkg  →  find_package(ImGui-SFML REQUIRED)
# Option B: vendored (recommended — paste imgui + imgui-sfml files into vendor/)
#
# Uncomment whichever matches your setup:

# --- Option A (vcpkg) ---
# find_package(ImGui-SFML REQUIRED)
# target_link_libraries(AlgoVisualizer ImGui-SFML::ImGui-SFML)

# --- Option B (vendored, default) ---
target_include_directories(AlgoVisualizer PRIVATE vendor)
file(GLOB IMGUI_SOURCES "vendor/*.cpp")
target_sources(AlgoVisualizer PRIVATE ${IMGUI_SOURCES})

# ── Copy assets next to executable ───────────────────────────────────────────
add_custom_command(TARGET AlgoVisualizer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:AlgoVisualizer>/assets
)
