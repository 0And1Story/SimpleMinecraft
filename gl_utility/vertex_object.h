/**
  * @file   vertex_object.h
  * @author 0And1Story
  * @date   2025-09-15
  * @brief  
  */

#pragma once

#include <glad/glad.h>

#include <iostream>
#include <array>

namespace OpenGL {

class VertexObject {
public:
    GLuint VAO;
    GLuint VBO;
    GLsizei vertex_count;

    using VertexData = std::array<GLfloat, 5>; // x, y, z, u, v

public:
    VertexObject() = default;
    VertexObject(const VertexObject&) = default;
    VertexObject(VertexObject&&) = default;
    VertexObject& operator=(const VertexObject&) = default;
    VertexObject& operator=(VertexObject&&) = default;

    template<size_t N>
    requires (N % 5 == 0)
    void Init(GLfloat (&vertices)[N]) {
        vertex_count = N / 5;

        // Create Vertex Array Object, Vertex Buffer Object
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        // Bind VAO, VBO
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertex_count * 5, vertices, GL_STATIC_DRAW);

        // Set attributes
        // position attribute
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        // texture coord attribute
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
    }

    void Init(GLfloat* vertices, size_t N) {
        if (N % 5 != 0) {
            std::cerr << "Vertex count must be a multiple of 5 (x, y, z, u, v)" << std::endl;
            glfwTerminate();
            exit(EXIT_FAILURE);
        }
        vertex_count = N / 5;

        // Create Vertex Array Object, Vertex Buffer Object
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        // Bind VAO, VBO
        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertex_count * 5, vertices, GL_STATIC_DRAW);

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
        glDrawArrays(GL_TRIANGLES, 0, vertex_count);
    }
};

}
