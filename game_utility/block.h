/**
  * @file   block.h
  * @author 0And1Story
  * @date   2025-09-10
  * @brief  
  */

#ifndef _BLOCK_H_
#define _BLOCK_H_

#include "gl_utility/gl_utility.h"

#include "assets.h"
#include "block_info.h"

namespace Game {

OpenGL::Shader block_shader;
OpenGL::Shader surface_shader;

void InitBlockShader() {
    block_shader.LoadFromFile("block.vert", "block.frag");
    surface_shader.LoadFromFile("surface.vert", "surface.frag");
}

void ReleaseBlockShader() {
    block_shader.Release();
    surface_shader.Release();
}

class Block {
public:
    float x, y, z;
    int id;
    static OpenGL::Block block;

    Block() : x(), y(), z(), id(-1) {}

    Block(float x, float y, float z, int id) : x(x), y(y), z(z), id(id) {
        if (id < 0 || id >= BLOCK_MAXID) {
            std::cerr << "Invalid block id: " << id << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    void Init(float x_, float y_, float z_, int id_) {
        if (id != -1) Release();
        x = x_;
        y = y_;
        z = z_;
        id = id_;
        if (id < 0 || id >= BLOCK_MAXID) {
            std::cerr << "Invalid block id: " << id << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    void Release() noexcept {
//        block.Release();
    }

    void Render(const glm::mat4& view, const glm::mat4& projection) {
        if (id == -1) return;

        block_shader.use();

        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(x, y, z));
//        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));

        block_shader.setMat4("model", model);
        block_shader.setMat4("view", view);
        block_shader.setMat4("projection", projection);

        block_shader.setInt("block_id", id);
        block_shader.setInt("BLOCK_MAXID", BLOCK_MAXID);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, block_textures_atlas.id);
        block_shader.setSampler2D("textureAtlas", block_textures_atlas.id, 0);

        glBindVertexArray(block.VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
        glBindVertexArray(0);
    }
};

OpenGL::Block Block::block{};

void InitBlockObject() {
    Block::block.Init();
}

void ReleaseBlockObject() {
    Block::block.Release();
}

}

#endif //_BLOCK_H_
