#pragma once

#include <glad/glad.h>

#include <iostream>

namespace OpenGL {

class Triangle {
public:
	using vertices_type = float[9];

	vertices_type& vertices;
	unsigned int VAO;
	unsigned int VBO;
	unsigned int shaderProgram;

	Triangle(vertices_type& vertices) : vertices(vertices) {
		// Create vertex array
		unsigned int VAO;
		glGenVertexArrays(1, &VAO);

		// Create and bind vertice buffers
		unsigned int VBO;
		glGenBuffers(1, &VBO);

		// Bind VAO and VBO
		glBindVertexArray(VAO);

		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		// Create vertex shader
		const char* vertexShaderSource =
			"#version 330 core\n"
			"layout(location = 0) in vec3 aPos;\n"
			"\n"
			"void main() {\n"
			"	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
			"}\n";

		unsigned int vertexShader;
		vertexShader = glCreateShader(GL_VERTEX_SHADER);

		glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
		glCompileShader(vertexShader);

		int success;
		char infoLog[512];
		glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(vertexShader, sizeof(infoLog), nullptr, infoLog);
			std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		}

		// Create fragment shader
		const char* fragmentShaderSource =
			"#version 330 core\n"
			"out vec4 FragColor;\n"
			"\n"
			"void main() {\n"
			"	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
			"}\n";

		unsigned int fragmentShader;
		fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

		glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
		glCompileShader(fragmentShader);

		glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
		if (!success) {
			glGetShaderInfoLog(fragmentShader, sizeof(infoLog), nullptr, infoLog);
			std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		}

		// Create shader program
		unsigned int shaderProgram;
		shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);

		// Clear shaders
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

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

	void draw() {
		glUseProgram(shaderProgram);
		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);
	}
};

}