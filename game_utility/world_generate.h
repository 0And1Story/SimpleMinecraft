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

constexpr int CHUNK_SIZE = 16;
constexpr int CHUNK_HEIGHT = 256;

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
            int max_height = static_cast<int>(h1 + h2) + 30;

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
    ChunkData blocks_data;
    using VertexData = OpenGL::VertexObject::VertexData;
    std::vector<VertexData> mesh;
    OpenGL::VertexObject surfaces{};

    Chunk(const Chunk&) = default;
    Chunk(Chunk&&) = default;
    Chunk& operator=(const Chunk&) = default;
    Chunk& operator=(Chunk&&) = default;

    explicit Chunk(const ChunkData& data) : chunk_x(data.chunk_x), chunk_z(data.chunk_z), blocks(CHUNK_SIZE * CHUNK_HEIGHT * CHUNK_SIZE), blocks_data(data), mesh() {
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

    void InitMesh() {
        static const int neighbor_offsets[6][3] = {
            {0, 1, 0},  // Top
            {0, -1, 0}, // Bottom
            {-1, 0, 0}, // Left
            {1, 0, 0},  // Right
            {0, 0, 1},  // Front
            {0, 0, -1}  // Back
        };

        static const std::vector<std::vector<VertexData>> face_vertices = {
                // --- Top (+Y)
                {{-0.5f,0.5f,-0.5f,0.0f,0.0f},
                {-0.5f,0.5f,0.5f,0.0f,1.0f},
                {0.5f,0.5f,0.5f,1.0f,1.0f},

                {-0.5f,0.5f,-0.5f,0.0f,0.0f},
                {0.5f,0.5f,0.5f,1.0f,1.0f},
                {0.5f,0.5f,-0.5f,1.0f,0.0f},},

                // --- Bottom (-Y)
                {{-0.5f,-0.5f,0.5f,0.0f,0.0f},
                {-0.5f,-0.5f,-0.5f,0.0f,1.0f},
                {0.5f,-0.5f,-0.5f,1.0f,1.0f},

                {-0.5f,-0.5f,0.5f,0.0f,0.0f},
                {0.5f,-0.5f,-0.5f,1.0f,1.0f},
                {0.5f,-0.5f,0.5f,1.0f,0.0f},},

                // --- Left (-X)
                {{-0.5f,-0.5f,-0.5f,0.0f,0.0f},
                {-0.5f,-0.5f,0.5f,1.0f,0.0f},
                {-0.5f,0.5f,0.5f,1.0f,1.0f},

                {-0.5f,-0.5f,-0.5f,0.0f,0.0f},
                {-0.5f,0.5f,0.5f,1.0f,1.0f},
                {-0.5f,0.5f,-0.5f,0.0f,1.0f},},

                // --- Right (+X)
                {{0.5f,-0.5f,0.5f,0.0f,0.0f},
                {0.5f,-0.5f,-0.5f,1.0f,0.0f},
                {0.5f,0.5f,-0.5f,1.0f,1.0f},

                {0.5f,-0.5f,0.5f,0.0f,0.0f},
                {0.5f,0.5f,-0.5f,1.0f,1.0f},
                {0.5f,0.5f,0.5f,0.0f,1.0f},},

                // --- Front (+Z)
                {{-0.5f,-0.5f,0.5f,0.0f,0.0f},
                {0.5f,-0.5f,0.5f,1.0f,0.0f},
                {0.5f,0.5f,0.5f,1.0f,1.0f},

                {-0.5f,-0.5f,0.5f,0.0f,0.0f},
                {0.5f,0.5f,0.5f,1.0f,1.0f},
                {-0.5f,0.5f,0.5f,0.0f,1.0f},},

                // --- Back (-Z)
                {{0.5f,-0.5f,-0.5f,0.0f,0.0f},
                {-0.5f,-0.5f,-0.5f,1.0f,0.0f},
                {-0.5f,0.5f,-0.5f,1.0f,1.0f},

                {0.5f,-0.5f,-0.5f,0.0f,0.0f},
                {-0.5f,0.5f,-0.5f,1.0f,1.0f},
                {0.5f,0.5f,-0.5f,0.0f,1.0f},},
        };

        for (int x = 0; x < CHUNK_SIZE; x++) {
            for (int y = 0; y < CHUNK_HEIGHT; y++) {
                for (int z = 0; z < CHUNK_SIZE; z++) {
                    int id = blocks_data[x, y, z];
                    if (id == -1) continue;

                    for (int face = 0; face < 6; face++) {
                        int nx = x + neighbor_offsets[face][0];
                        int ny = y + neighbor_offsets[face][1];
                        int nz = z + neighbor_offsets[face][2];

                        if (isAir(nx, ny, nz)) {
                            for (const auto& vertex : face_vertices[face]) {
                                mesh.push_back({
                                    vertex[0] + chunk_x * CHUNK_SIZE + x,
                                    vertex[1] + y,
                                    vertex[2] + chunk_z * CHUNK_SIZE + z,
                                    (vertex[3] + id) / float(BLOCK_MAXID),
                                    1.0f - (vertex[4] + face) / 6.0f
//                                    vertex[3],
//                                    vertex[4]
                                });
                            }
                        }
                    }
                }
            }
        }

        surfaces.Init(reinterpret_cast<GLfloat*>(mesh.data()), mesh.size() * 5);
    }

    void UpdateMesh() {
        mesh.clear();
        surfaces.Release();
        InitMesh();
    }

    [[nodiscard]] bool isAir(int x, int y, int z) const {
        if (x < 0 || x >= CHUNK_SIZE || y < 0 || y >= CHUNK_HEIGHT || z < 0 || z >= CHUNK_SIZE) {
            return true; // Out of bounds is considered air
        }
        return blocks_data[x, y, z] == -1;
    }

    void Release() noexcept {
        for (auto& block : blocks) {
            block.Release();
        }
    }

    void Render(const glm::mat4& view, const glm::mat4& projection) {
//        for (auto& block : blocks) {
//            block.Render(view, projection);
//        }
        if (mesh.empty()) UpdateMesh();

        surface_shader.use();

        glm::mat4 model = glm::mat4(1.0f);
        surface_shader.setMat4("model", model);
        surface_shader.setMat4("view", view);
        surface_shader.setMat4("projection", projection);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, block_textures_atlas.id);
        surface_shader.setSampler2D("textureAtlas", block_textures_atlas.id, 0);

        surfaces.Render();
    }
};

class ChunkLoader {
public:
    int center_chunk_x, center_chunk_z;
    std::vector<Chunk> loaded_chunks; // Ring buffer
    PerlinNoise perlin;

public:
    ChunkLoader() = default;
    ChunkLoader(const ChunkLoader&) = default;
    ChunkLoader(ChunkLoader&&) = default;
    ChunkLoader& operator=(const ChunkLoader&) = default;
    ChunkLoader& operator=(ChunkLoader&&) = default;

    ChunkLoader(int center_x, int center_z, const PerlinNoise& pn)
        : center_chunk_x(center_x), center_chunk_z(center_z), perlin(pn) {
        LoadChunks();
    }

    void LoadChunks() {
        loaded_chunks.clear();
        for (int dx = -CHUNK_LOAD_RADIUS; dx <= CHUNK_LOAD_RADIUS; dx++) {
            for (int dz = -CHUNK_LOAD_RADIUS; dz <= CHUNK_LOAD_RADIUS; dz++) {
                int chunk_x = center_chunk_x + dx;
                int chunk_z = center_chunk_z + dz;
                ChunkData data = GenerateChunk(chunk_x, chunk_z, perlin);
                loaded_chunks.emplace_back(data);
            }
        }
    }

    void UpdateChunks(int new_center_x, int new_center_z) {
        if (new_center_x == center_chunk_x && new_center_z == center_chunk_z) return;

        std::clog << "UpdateChunkCenter: (" << new_center_x << ", " << new_center_z << ")" << std::endl;

        int buffer_index = 0;
        for (int dx = -CHUNK_LOAD_RADIUS; dx <= CHUNK_LOAD_RADIUS; dx++) {
            for (int dz = -CHUNK_LOAD_RADIUS; dz <= CHUNK_LOAD_RADIUS; dz++) {
                int chunk_x = new_center_x + dx;
                int chunk_z = new_center_z + dz;

                if (!withinLoadRadius(chunk_x, chunk_z, center_chunk_x, center_chunk_z)) {
                    while (withinLoadRadius(loaded_chunks[buffer_index].chunk_x, loaded_chunks[buffer_index].chunk_z, new_center_x, new_center_z)) {
                        buffer_index = (buffer_index + 1) % ((CHUNK_LOAD_RADIUS * 2 + 1) * (CHUNK_LOAD_RADIUS * 2 + 1));
                    }

                    ChunkData data = GenerateChunk(chunk_x, chunk_z, perlin);
                    loaded_chunks[buffer_index].Release();
                    loaded_chunks[buffer_index] = Chunk(data);
                }
            }
        }

        center_chunk_x = new_center_x;
        center_chunk_z = new_center_z;
    }

    void Render(const glm::mat4& view, const glm::mat4& projection) {
        for (auto& chunk : loaded_chunks) {
            chunk.Render(view, projection);
        }
    }

    void Release() noexcept {
        for (auto& chunk : loaded_chunks) {
            chunk.Release();
        }
        loaded_chunks.clear();
    }

private:
    [[nodiscard]] static bool withinLoadRadius(int chunk_x, int chunk_z, int chunk_center_x, int chunk_center_z) {
        return std::abs(chunk_x - chunk_center_x) <= CHUNK_LOAD_RADIUS &&
               std::abs(chunk_z - chunk_center_z) <= CHUNK_LOAD_RADIUS;
    }
};

}

#endif //_WORLD_GENERATE_H_
