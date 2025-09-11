/**
  * @file   block.h
  * @author 0And1Story
  * @date   2025-09-10
  * @brief  
  */

#pragma once

#include <glad/glad.h>

#include <iostream>

namespace OpenGL {

class Block {
public:
    GLuint VAO;
    GLuint VBO;

    Block() = default;

    Block(float x_offset, float y_offset, float z_offset) {
        static const float vertices[] = {
                // --- Front (+Z)
                -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v4
                0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   // v5
                0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v6

                -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v4
                0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v6
                -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   // v7

                // --- Back (-Z)
                0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   // v1
                -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   // v0
                -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   // v3

                0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   // v1
                -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   // v3
                0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   // v2

                // --- Left (-X)
                -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   // v0
                -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,   // v4
                -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v7

                -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,   // v0
                -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v7
                -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,   // v3

                // --- Right (+X)
                0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v5
                0.5f, -0.5f, -0.5f,  1.0f, 0.0f,   // v1
                0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   // v2

                0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v5
                0.5f,  0.5f, -0.5f,  1.0f, 1.0f,   // v2
                0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   // v6

                // --- Top (+Y)
                -0.5f,  0.5f, -0.5f,  0.0f, 0.0f,   // v3
                -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,   // v7
                0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v6

                -0.5f,  0.5f, -0.5f,  0.0f, 0.0f,   // v3
                0.5f,  0.5f,  0.5f,  1.0f, 1.0f,   // v6
                0.5f,  0.5f, -0.5f,  1.0f, 0.0f,   // v2

                // --- Bottom (-Y)
                -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v4
                -0.5f, -0.5f, -0.5f,  0.0f, 1.0f,   // v0
                0.5f, -0.5f, -0.5f,  1.0f, 1.0f,   // v1

                -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,   // v4
                0.5f, -0.5f, -0.5f,  1.0f, 1.0f,   // v1
                0.5f, -0.5f,  0.5f,  1.0f, 0.0f    // v5
        };

        // Create Vertex Array Object, Vertex Buffer Object
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        // Bind VAO, VBO
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 36 * 5, vertices, GL_STATIC_DRAW);

        // Set attributes
        // position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // texture coord attribute
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }

    void Release() noexcept {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    void Render() {
        // Draw elements
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }
};

}
