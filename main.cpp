#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>

#include "gl_utility/gl_utility.h"
#include "game_utility/game_utility.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"

const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

const float camera_speed = 5.0f;
const float mouse_sensitivity = 0.1f;

glm::vec3 camera_pos;
glm::vec3 camera_front;
glm::vec3 camera_up;

float yaw = -90.0f;
float pitch = 0.0f;
float mouse_last_x = -1.0f, mouse_last_y = -1.0f;

float delta_time = 0.0f;
float last_frame = 0.0f;

bool enable_cursor = false;

Game::ChunkLoader world;

// Resize viewport when changing the size of window
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
	static int alt_status = GLFW_RELEASE;
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		camera_pos += glm::normalize(glm::vec3(camera_front.x, 0, camera_front.z)) * camera_speed * delta_time;
        world.UpdateChunks(static_cast<int>(floor(camera_pos.x / Game::CHUNK_SIZE)), static_cast<int>(floor(camera_pos.z / Game::CHUNK_SIZE)));
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		camera_pos -= glm::normalize(glm::vec3(camera_front.x, 0, camera_front.z)) * camera_speed * delta_time;
        world.UpdateChunks(static_cast<int>(floor(camera_pos.x / Game::CHUNK_SIZE)), static_cast<int>(floor(camera_pos.z / Game::CHUNK_SIZE)));
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		camera_pos -= glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed * delta_time;
        world.UpdateChunks(static_cast<int>(floor(camera_pos.x / Game::CHUNK_SIZE)), static_cast<int>(floor(camera_pos.z / Game::CHUNK_SIZE)));
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		camera_pos += glm::normalize(glm::cross(camera_front, camera_up)) * camera_speed * delta_time;
        world.UpdateChunks(static_cast<int>(floor(camera_pos.x / Game::CHUNK_SIZE)), static_cast<int>(floor(camera_pos.z / Game::CHUNK_SIZE)));
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
		camera_pos += camera_up * camera_speed * delta_time;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
		camera_pos -= camera_up * camera_speed * delta_time;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_PRESS) {
		alt_status = GLFW_PRESS;
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_ALT) == GLFW_RELEASE) {
		if (alt_status == GLFW_PRESS) {
			if (enable_cursor) {
				enable_cursor = false;
				glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
				mouse_last_x = -1.0f;
				mouse_last_y = -1.0f;
			} else {
				enable_cursor = true;
				glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
			}
		}
		alt_status = GLFW_RELEASE;
	}
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	if (enable_cursor) return;

	if (mouse_last_x < 0 && mouse_last_y < 0) {
		mouse_last_x = xpos;
		mouse_last_y = ypos;
	}

	float xoffset = xpos - mouse_last_x;
	float yoffset = mouse_last_y - ypos;
	mouse_last_x = xpos;
	mouse_last_y = ypos;

	xoffset *= mouse_sensitivity;
	yoffset *= mouse_sensitivity;
	yaw += xoffset;
	pitch += yoffset;

	if (pitch > 90.0f - 1e-3f) pitch = 90.0f - 1e-3f;
	if (pitch < -90.0f + 1e-3f) pitch = -90.0f + 1e-3f;

	glm::vec3 front;
	front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	camera_front = glm::normalize(front);
}

int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Minecraft", nullptr, nullptr);
	if (window == nullptr) {
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// Enable Depth Test
	glEnable(GL_DEPTH_TEST);
    // Enable Face Culling
    glEnable(GL_CULL_FACE);

	glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Set mouse callback
	glfwSetCursorPosCallback(window, mouse_callback);

	// Hide the cursor
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// Init shader
    Game::LoadBlockTextures();
    Game::InitBlockObject();
    Game::InitBlockShader();

    OpenGL::Sky sky;
    OpenGL::Shader sky_shader{};
    sky_shader.LoadFromFile("skybox.vert", "skybox.frag");

    Game::PerlinNoise perlin;
    world = Game::ChunkLoader(0, 0, perlin);
//    Game::ChunkData chunk_data = Game::GenerateChunk(0, 0, perlin);
//    Game::Chunk chunk(chunk_data);

	camera_pos = glm::vec3(0.0f, 40.0f, 0.0f);
	camera_front = glm::vec3(0.0f, 0.0f, -1.0f);
	camera_up = glm::vec3(0.0f, 1.0f, 0.0f);

	// Wireframe Mode
	//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	// Render Loop
	while (!glfwWindowShouldClose(window)) {
		// Input Processing:
		float current_frame = glfwGetTime();
		delta_time = current_frame - last_frame;
		last_frame = current_frame;
		processInput(window);

		// Render Works:
		glClearColor(0.2, 0.3, 0.3, 1.0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

//		model = glm::rotate(model, (float)glfwGetTime() * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));
		view = glm::lookAt(camera_pos, camera_pos + camera_front, camera_up);
		projection = glm::perspective(glm::radians(45.0f), (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT, 0.1f, 1000.0f);

        // Render Sky
        glDepthMask(GL_FALSE);
        sky_shader.use();
        sky_shader.setMat4("invProjection", glm::inverse(projection));
        sky_shader.setMat4("invView", glm::inverse(glm::mat4(glm::mat3(view))));
        sky.Render();
        glDepthMask(GL_TRUE);

        // Render Block
        world.Render(view, projection);
//        chunk.Render(view, projection);

		// Get Events and Swap Buffers:
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

    // Release resources
    sky.Release();
    sky_shader.Release();

    world.Release();
//    chunk.Release();

    Game::ReleaseBlockObject();
    Game::ReleaseBlockShader();
    Game::ReleaseBlockTextures();

	glfwTerminate();
	return 0;
}
