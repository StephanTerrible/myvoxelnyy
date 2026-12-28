cmake_minimum_required(VERSION 4.3)
set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic" CACHE STRING "")
project(voxelengine)
set(CMAKE_CXX_STANDARD 20)
set(GLFW_BUILD_EXAMPLES OFF CACHE INTERNAL "Build GLFW library examples")
set(GLFW_BUILD_TESTS OFF CACHE INTERNAL "Build GLFW library tests")
set(GLFW_BUILD_DOCS OFF CACHE INTERNAL "Build GLFW library documentation")
find_package(ZLIB REQUIRED)
find_package(PNG REQUIRED)
add_subdirectory(external/glfw/glfw351)
add_subdirectory(external/glew/glew1488)
add_subdirectory(external/glm-master/glm-master)
add_executable(voxelengine
        window/Window.h
        external/glew/glew1488/src/glew.c
        voxel_engine.cpp
        window/Events.cpp
        window/Events.h
        window/Window.cpp
        graphics/Shader.cpp
        graphics/Shader.h
        res/main.glslf
        res/main.glslv
        res/img.png
        loaders/png_loading.cpp
        loaders/png_loading.h
        graphics/Texture.cpp
        graphics/Texture.h
        window/Camera.cpp
        window/Camera.h
        graphics/Mesh.cpp
        graphics/Mesh.h
        voxels/voxel.cpp
        voxels/voxel.h
        voxels/Chunk.cpp
        voxels/Chunk.h
        graphics/VoxelRenderer.cpp
        graphics/VoxelRenderer.h
        voxels/Chunks.cpp
        voxels/Chunks.h
        graphics/LineBatch.cpp
        graphics/LineBatch.h
        files/files.cpp
        files/files.h
        lightning/Lightmap.cpp
        lightning/Lightmap.h
        lightning/LightSolver.cpp
        lightning/LightSolver.h
        lightning/Lighting.cpp
        lightning/Lighting.h
        voxels/Block.cpp
        voxels/Block.h

)
target_include_directories(voxelengine PRIVATE
        external/glfw/glfw351/include
        external/glew/glew1488/include
        external/glm-master/glm-master
)

target_compile_definitions(voxelengine PRIVATE
        GLEW_STATIC
)
target_link_libraries(voxelengine PRIVATE
        ws2_32
        glfw
        opengl32
        PNG::PNG
        ZLIB::ZLIB
        glm::glm
)
if(MINGW)
    target_link_options(voxelengine PRIVATE  -static-libgcc -static-libstdc++)
endif()



