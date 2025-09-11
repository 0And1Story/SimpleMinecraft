#pragma once

#include <glad/glad.h>

#include <iostream>

#include "stb/stb_image.h"

namespace OpenGL {

class Texture {
public:
	GLuint id;

	Texture() = default;
    Texture(const Texture&) = default;
    Texture(Texture&&) = default;
    Texture& operator=(const Texture&) = default;
    Texture& operator=(Texture&&) = default;

	void LoadFromFile(const char* file_path) {
		// Load image
		int width, height, nrChannels;
		stbi_set_flip_vertically_on_load(true);
		unsigned char* image_data = stbi_load(file_path, &width, &height, &nrChannels, STBI_rgb_alpha);

		if (image_data == nullptr) {
			std::cerr << "Failed to load texture: " << file_path << std::endl;
			glfwTerminate();
            exit(EXIT_FAILURE);
		}

		// Create texture
		GLuint texture;
		glGenTextures(1, &texture);
		glBindTexture(GL_TEXTURE_2D, texture);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_data);

		// Set texture wrap and filter modes
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		// Release image data
		stbi_image_free(image_data);

		// Export
		this->id = texture;
	}

	void Release() noexcept {
		glDeleteTextures(1, &id);
	}

	void SetTexParameteri(GLenum pname, GLint param) {
		glBindTexture(GL_TEXTURE_2D, id);
		glTexParameteri(GL_TEXTURE_2D, pname, param);
	}
};

}