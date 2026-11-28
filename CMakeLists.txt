cmake_minimum_required(VERSION 3.21)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug") # "Debug" or "Release"
endif()

project(setup-implot3d-opengl-mingw LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# =============================================================================
# Paths (All library versions visible in one place)
# =============================================================================
set(LIBS_ROOT "C:/libs")
set(IMGUI_PATH "${LIBS_ROOT}/imgui-1.93.1")
set(IMPLOT3D_PATH "${LIBS_ROOT}/implot3d-0.5")
set(GLAD_PATH "${LIBS_ROOT}/glad-0.1.36/opengl-3.3")

# =============================================================================
# Target
# =============================================================================
set(APP_TARGET app)

set(PROJECT_SOURCES
    src/main.cpp
)

add_executable(${APP_TARGET} ${PROJECT_SOURCES})

target_include_directories(${APP_TARGET} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# =============================================================================
# Packages & Libraries
# =============================================================================

# --- GLAD (OpenGL 3.3 Core loader) -------------------------------------------
add_library(glad STATIC
    "${GLAD_PATH}/src/glad.c"
)
target_include_directories(glad PUBLIC
    "${GLAD_PATH}/include"
)

# --- Dear ImGui (OpenGL 3.3 backend) -----------------------------------------
add_library(imgui STATIC
    "${IMGUI_PATH}/imgui.cpp"
    "${IMGUI_PATH}/imgui_demo.cpp"
    "${IMGUI_PATH}/imgui_draw.cpp"
    "${IMGUI_PATH}/imgui_tables.cpp"
    "${IMGUI_PATH}/imgui_widgets.cpp"
    "${IMGUI_PATH}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(imgui PUBLIC
    "${IMGUI_PATH}"
    "${IMGUI_PATH}/backends"
)
target_compile_definitions(imgui PUBLIC
    IMGUI_IMPL_OPENGL_LOADER_GLAD
)
target_link_libraries(imgui PUBLIC
    glad
)

# --- ImPlot3D ----------------------------------------------------------------
add_library(implot3d STATIC
    "${IMPLOT3D_PATH}/implot3d.cpp"
    "${IMPLOT3D_PATH}/implot3d_demo.cpp"
    "${IMPLOT3D_PATH}/implot3d_items.cpp"
    "${IMPLOT3D_PATH}/implot3d_meshes.cpp"
)
target_include_directories(implot3d PUBLIC
    "${IMPLOT3D_PATH}"
)
target_link_libraries(implot3d PUBLIC
    imgui
)

# =============================================================================
# Link Libraries, Flags & Stripping
# =============================================================================
target_link_libraries(${APP_TARGET} PRIVATE
    implot3d
    imgui
    glad
    opengl32
)

target_link_options(${APP_TARGET} PRIVATE -static -static-libgcc -static-libstdc++)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_link_options(${APP_TARGET} PRIVATE -mconsole)
else()
    target_compile_options(${APP_TARGET} PRIVATE -Os)
    target_link_options(${APP_TARGET} PRIVATE -s -mwindows)
endif()
