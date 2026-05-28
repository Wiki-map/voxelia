#include "chunk.hpp"

#include <iostream>

void Chunk::init(vec3 pos,Texture2D mesh_texture) {
    mesh.init(mesh_texture);
    this->pos = pos;
}

void Chunk::generate_data(std::function<int32_t(float,float)> noise_func) {

    std::array<std::array<int32_t,CHUNK_SIZE>,CHUNK_SIZE> height_map;

    for (int x=0; x<CHUNK_SIZE; x++) {
        for (int z=0; z<CHUNK_SIZE; z++) {
            height_map[x][z] = noise_func(x,z);
        }
    }

    for (int x=0; x<CHUNK_SIZE; x++) {
        for (int y=0; y<CHUNK_SIZE; y++) {
            for (int z=0; z<CHUNK_SIZE; z++) {
                if (y > height_map[x][z]) voxels[x*CHUNK_SIZE*CHUNK_SIZE + y*CHUNK_SIZE + z] = BlockType::AIR;
                else if (y == height_map[x][z]) voxels[x*CHUNK_SIZE*CHUNK_SIZE + y*CHUNK_SIZE + z] = BlockType::GRASS;
                else if (y >= height_map[x][z] - 2) voxels[x*CHUNK_SIZE*CHUNK_SIZE + y*CHUNK_SIZE + z] = BlockType::DIRT;
                else voxels[x*CHUNK_SIZE*CHUNK_SIZE + y*CHUNK_SIZE + z] = BlockType::STONE;
            }
        }
    }
}

IRectangle Chunk::get_block_type_texture_cords(BlockType type) {
    if (type == BlockType::STONE) return IRectangle(0,0,8,8);
    if (type == BlockType::DIRT) return IRectangle(8,8,8,8);
    if (type == BlockType::GRASS) return IRectangle(8,0,8,8);
    if (type == BlockType::SAND) return IRectangle(0,8,8,8);
    return IRectangle(0,0,0,0);
}

void Chunk::push_cube(int32_t x,int32_t y,int32_t z,vec3 pos) {

    vec3 top_pos = pos;
    vec3 top_top_right = top_pos; top_top_right.x += 1.0f;
    vec3 top_bot_left = top_pos; top_bot_left.z += 1.0f;
    vec3 top_bot_right = top_bot_left; top_bot_right.x += 1.0f;

    vec3 bot_pos = top_pos; bot_pos.y -= 1.0f;
    vec3 bot_top_right = bot_pos; bot_top_right.x += 1.0f;
    vec3 bot_bot_left = bot_pos; bot_bot_left.z += 1.0f;
    vec3 bot_bot_right = bot_bot_left; bot_bot_right.x += 1.0f;

    if (get_block(x,y,z) == BlockType::AIR) return;

    IRectangle tex_uv = get_block_type_texture_cords(get_block(x,y,z));

    if (get_block(x,y+1,z) == BlockType::AIR) {
        mesh.push_face(top_pos,top_top_right,top_bot_left,top_bot_right,tex_uv,CubeMesh::NormalType::UP);
    }
    if (get_block(x,y-1,z) == BlockType::AIR) {
        mesh.push_face(bot_bot_left,bot_bot_right,bot_pos,bot_top_right,tex_uv,CubeMesh::NormalType::DOWN);
    }


    if (get_block(x-1,y,z) == BlockType::AIR) { 
        mesh.push_face(top_pos,top_bot_left,bot_pos,bot_bot_left,tex_uv,CubeMesh::NormalType::LEFT);
    }
    if (get_block(x+1,y,z) == BlockType::AIR) {
        mesh.push_face(top_bot_right,top_top_right,bot_bot_right,bot_top_right,tex_uv,CubeMesh::NormalType::RIGHT);
    }

    if (get_block(x,y,z+1)  == BlockType::AIR) {
        mesh.push_face(top_bot_left,top_bot_right,bot_bot_left,bot_bot_right,tex_uv,CubeMesh::NormalType::FRONT);
    }
    if (get_block(x,y,z-1)  == BlockType::AIR) {
        mesh.push_face(top_top_right,top_pos,bot_top_right,bot_pos,tex_uv,CubeMesh::NormalType::BACK);
    }

}

BlockType Chunk::get_block(int32_t x,int32_t y,int32_t z) {
    if (x < 0 || y < 0 || z < 0 || x >= CHUNK_SIZE || y >= CHUNK_SIZE || z >= CHUNK_SIZE) return BlockType::AIR;
    return voxels[x*CHUNK_SIZE*CHUNK_SIZE + y*CHUNK_SIZE + z];
}

void Chunk::generate_mesh() {
    mesh.clear_data();
    for (int x=0; x<CHUNK_SIZE; x++) {
        for (int y=0; y<CHUNK_SIZE; y++) {
            for (int z=0; z<CHUNK_SIZE; z++) {
                push_cube(x,y,z,pos + vec3(x,y,z));
            }
        }
    }
    mesh.update_data();
}

void Chunk::clean() {
    mesh.clean();
}