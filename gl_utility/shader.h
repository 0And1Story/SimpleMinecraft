#pragma once

#include <glad/glad.h>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

namespace OpenGL {

unsigned int loadShaderFromFile(const char* path, GLenum type) {
	std::string code;
	std::ifstream file;

	try {
		file.open(path);
		std::stringstream shaderStream;
		shaderStream << file.rdbuf();
		file.close();
		code = shaderStream.str();
	} catch (std::ifstream::failure e) {
		std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
	}

	const char* vertexShaderSource = code.c_str();

	unsigned int shader;
	shader = glCreateShader(type);

	glShaderSource(shader, 1, &vertexShaderSource, nullptr);
	glCompileShader(shader);

	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
		if (type == GL_VERTEX_SHADER) std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		else if (type == GL_FRAGMENT_SHADER) std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		else std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	return shader;
}

unsigned int loadShaderFromSource(const char* source, GLenum type) {
	const char* vertexShaderSource = source;

	unsigned int shader;
	shader = glCreateShader(type);

	glShaderSource(shader, 1, &vertexShaderSource, nullptr);
	glCompileShader(shader);

	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, sizeof(infoLog), nullptr, infoLog);
		if (type == GL_VERTEX_SHADER) std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
		else if (type == GL_FRAGMENT_SHADER) std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
		else std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	return shader;
}

class Shader {
public:
	unsigned int id;

	Shader() = default;

	Shader(const char* vertexPath, const char* fragmentPath) {
		LoadFromSource(vertexPath, fragmentPath);
	}

	void LoadFromSource(const char* vertexSource, const char* fragmentSource) {
		unsigned int vertexShader, fragmentShader;
		vertexShader = loadShaderFromSource(vertexSource, GL_VERTEX_SHADER);
		fragmentShader = loadShaderFromSource(fragmentSource, GL_FRAGMENT_SHADER);

		// Create shader program
		unsigned int shaderProgram;
		shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);

		int success;
		char infoLog[512];
		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
			std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
		}

		// Clear shaders
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		// Export:
		id = shaderProgram;
	}

	void LoadFromFile(const char* vertexPath, const char* fragmentPath) {
		unsigned int vertexShader, fragmentShader;
		vertexShader = loadShaderFromFile(vertexPath, GL_VERTEX_SHADER);
		fragmentShader = loadShaderFromFile(fragmentPath, GL_FRAGMENT_SHADER);

		// Create shader program
		unsigned int shaderProgram;
		shaderProgram = glCreateProgram();
		glAttachShader(shaderProgram, vertexShader);
		glAttachShader(shaderProgram, fragmentShader);
		glLinkProgram(shaderProgram);

		int success;
		char infoLog[512];
		glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
		if (!success) {
			glGetProgramInfoLog(shaderProgram, sizeof(infoLog), nullptr, infoLog);
			std::cout << "ERROR::SHADER::PROGRAM::LINK_FAILED\n" << infoLog << std::endl;
		}

		// Clear shaders
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);

		// Export:
		id = shaderProgram;
	}

	void Release() noexcept {
		glDeleteProgram(id);
		id = 0;
	}

	void use() {
		glUseProgram(id);
	}

	void setFloat(const char* name, float value) {
		glUniform1f(glGetUniformLocation(id, name), value);
	}

	void setInt(const char* name, int value) {
		glUniform1i(glGetUniformLocation(id, name), value);
	}

	void setMat4(const char* name, const glm::mat4& mat) {
		glUniformMatrix4fv(glGetUniformLocation(id, name), 1, GL_FALSE, glm::value_ptr(mat));
	}

	void setSampler2D(const char* name, GLuint texture, GLint texture_unit) {
		glActiveTexture(GL_TEXTURE0 + texture_unit);
		glBindTexture(GL_TEXTURE_2D, texture);
		glUniform1i(glGetUniformLocation(id, name), texture_unit);
	}
};

}