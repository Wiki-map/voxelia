#pragma once

#include "extern/cgm.hpp"
#include <functional>
#include <array>
#include "engine/gfx/cube_mesh.hpp"

#define CHUNK_SIZE 32

enum class BlockType {
    STONE,
    GRASS,
    SAND,
    DIRT,
    AIR
};

struct Chunk {
    void init(vec3 pos,Texture2D mesh_texture);
    void generate_data(std::function<int32_t(float,float)> noise_func);
    void generate_mesh();
    void push_cube(int32_t x,int32_t y,int32_t z,vec3 pos);
    BlockType get_block(int32_t x,int32_t y,int32_t z);
    IRectangle get_block_type_texture_cords(BlockType type);
    void clean();

    vec3 pos;
    std::array<BlockType,CHUNK_SIZE*CHUNK_SIZE*CHUNK_SIZE + 10> voxels;
    CubeMesh mesh;
};