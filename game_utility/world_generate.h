/**
  * @file   world_generate.h
  * @author 0And1Story
  * @date   2025-09-10
  * @brief  
  */

#ifndef _WORLD_GENERATE_H_
#define _WORLD_GENERATE_H_

#include "perlin_noise.h"
#include "block.h"

namespace Game {

const int CHUNK_SIZE = 16;
const int CHUNK_HEIGHT = 256;

struct ChunkData {
    int chunk_x, chunk_z;
    std::vector<int> blocks;

    ChunkData() : chunk_x(0), chunk_z(0), blocks(CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE, -1) {}

    int& operator[](int x, int y, int z) {
        return blocks[x * CHUNK_HEIGHT * CHUNK_SIZE + y * CHUNK_SIZE + z];
    }

    const int& operator[](int x, int y, int z) const {
        return blocks[x * CHUNK_HEIGHT * CHUNK_SIZE + y * CHUNK_SIZE + z];
    }
};

ChunkData GenerateChunk(int chunk_x, int chunk_z, PerlinNoise& perlin) {
    ChunkData chunk_data{};
    chunk_data.chunk_x = chunk_x;
    chunk_data.chunk_z = chunk_z;

    for (int x = 0; x < CHUNK_SIZE; x++) {
        for (int z = 0; z < CHUNK_SIZE; z++) {
            // World coordinates
            int world_x = chunk_x * CHUNK_SIZE + x;
            int world_z = chunk_z * CHUNK_SIZE + z;

            // Generate height using Perlin noise (Octaves)
            float h1 = perlin.noise2D(world_x * 0.01f, world_z * 0.01f) * 20.0f;
            float h2 = perlin.noise2D(world_x * 0.1f, world_z * 0.1f) * 5.0f;
            int max_height = static_cast<int>(h1 + h2) + 50;

            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                if (y == 0) {
                    chunk_data[x, y, z] = 0; // Bedrock
                } else if (y < max_height - 4) {
                    chunk_data[x, y, z] = 1; // Stone
                } else if (y < max_height) {
                    chunk_data[x, y, z] = 3; // Dirt
                } else if (y == max_height) {
                    chunk_data[x, y, z] = 2; // Grass
                } else {
                    chunk_data[x, y, z] = -1; // Air
                }
            }
        }
    }

    return chunk_data;
}

class Chunk {
public:
    int chunk_x, chunk_z;
    std::vector<Block> blocks;

    explicit Chunk(const ChunkData& data) : chunk_x(data.chunk_x), chunk_z(data.chunk_z), blocks(CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE) {
        for (int x = 0; x < CHUNK_SIZE; x++) {
            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                for (int z = 0; z < CHUNK_SIZE; z++) {
                    int id = data[x, y, z];
                    if (id != -1) {
                        blocks[x * CHUNK_HEIGHT * CHUNK_SIZE + y * CHUNK_SIZE + z]
                        .Init(chunk_x * CHUNK_SIZE + x, y, chunk_z * CHUNK_SIZE + z, id);
                    }
                }
            }
        }
    }

    void Release() noexcept {
        for (auto& block : blocks) {
            block.Release();
        }
    }

    void Render(const glm::mat4& view, const glm::mat4& projection) {
        for (auto& block : blocks) {
            block.Render(view, projection);
        }
    }
};

}

#endif //_WORLD_GENERATE_H_
