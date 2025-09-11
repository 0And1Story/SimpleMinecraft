#pragma once

#include <glad/glad.h>

#include <iostream>

namespace OpenGL {

template<size_t N>
class Polygon {
public:
	using vertices_type = float[3 * N];

	vertices_type& vertices;
	unsigned int VAO;
	unsigned int VBO;
	unsigned int shaderProgram;

	Polygon(vertices_type& vertices, const char* vertex_shader_path, const char* fragment_shader_path) : vertices(vertices) {
		// Generate indices
		unsigned int indices[3 * (N - 2)]{};
		for (int i = 0; i < N - 2; ++i) {
			indices[3 * i] = 0;
			indices[3 * i + 1] = i + 1;
			indices[3 * i + 2] = i + 2;
		}

		// Create vertex array
		unsigned int VAO;
		glGenVertexArrays(1, &VAO);

		// Create and bind vertice buffers
		unsigned int VBO;
		glGenBuffers(1, &VBO);

		// Create element buffer object
		unsigned int EBO;
		glGenBuffers(1, &EBO);

		// Bind VAO, VBO and EBO
		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		// Create vertex shader
		unsigned int vertexShader;
		vertexShader = loadShaderFromFile(vertex_shader_path, GL_VERTEX_SHADER);

		// Create fragment shader
		unsigned int fragmentShader;
		fragmentShader = loadShaderFromFile(fragment_shader_path, GL_FRAGMENT_SHADER);

		// Create shader program
		unsigned int shaderProgram;
		shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);

		// Clear shaders
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		int success;
		char infoLog[512];
		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
			std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
		}

		glVertexAttribPointer(0, 3, GL_FLOAT, false, 3 * sizeof(float), 0);
		glEnableVertexAttribArray(0);

		// Export:
		this->VAO = VAO;
		this->VBO = VBO;
		this->shaderProgram = shaderProgram;
	}

	Polygon(vertices_type& vertices, const Shader& shader) : vertices(vertices) {
		// Generate indices
		unsigned int indices[3 * (N - 2)]{};
		for (int i = 0; i < N - 2; ++i) {
			indices[3 * i] = 0;
			indices[3 * i + 1] = i + 1;
			indices[3 * i + 2] = i + 2;
		}

		// Create vertex array
		unsigned int VAO;
		glGenVertexArrays(1, &VAO);

		// Create and bind vertice buffers
		unsigned int VBO;
		glGenBuffers(1, &VBO);

		// Create element buffer object
		unsigned int EBO;
		glGenBuffers(1, &EBO);

		// Bind VAO, VBO and EBO
		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		// Set shader
		shaderProgram = shader.id;

		glVertexAttribPointer(0, 3, GL_FLOAT, false, 3 * sizeof(float), 0);
		glEnableVertexAttribArray(0);

		// Export:
		this->VAO = VAO;
		this->VBO = VBO;
		this->shaderProgram = shaderProgram;
	}

	void draw() {
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, 3 * (N - 2), GL_UNSIGNED_INT, 0);
	}
};

}