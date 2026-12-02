
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void proccess_inputs(GLFWwindow* window);

const char* vertexShaderSource =
	"#version 330 core\n"
	"layout (location = 0) in vec3 aPos;\n"
	"void main()\n"
	"{\n"
	"	gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0f);\n"
	"}\0";
const char* fragmentShaderSource_orange =
	"#version 330 core\n"
	"out vec4 FragColor;\n"
	"void main()\n"
	"{\n"
	"	FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
	"}\0";
const char* fragmentShaderSource_yellow =
	"#version 330 core\n"
	"out vec4 FragColor;\n"
	"void main()\n"
	"{\n"
	"	FragColor = vec4(1.0f, 1.0f, 0.0f, 1.0f);\n"
	"}\0";

int main()
{
	// 1. GLFW Initialization and window hints
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// 2. Window initialization

	GLFWwindow* window = glfwCreateWindow(
		WIDTH, HEIGHT, "Exercises 1", NULL, NULL
	);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window\n" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	// GLAD verification

	if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD\n" << std::endl;
		return -1;
	}

	glViewport(0, 0, WIDTH, HEIGHT);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Shader compiling

	unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
	unsigned int fragmentShader_orange = glCreateShader(GL_FRAGMENT_SHADER);
	unsigned int fragmentShader_yellow = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glShaderSource(fragmentShader_orange, 1, &fragmentShaderSource_orange, NULL);
	glShaderSource(fragmentShader_yellow, 1, &fragmentShaderSource_yellow, NULL);
	glCompileShader(vertexShader);
	glCompileShader(fragmentShader_orange);
	glCompileShader(fragmentShader_yellow);

	unsigned int shaderProgram_orange = glCreateProgram();
	glAttachShader(shaderProgram_orange, vertexShader);
	glAttachShader(shaderProgram_orange, fragmentShader_orange);
	glLinkProgram(shaderProgram_orange);

	unsigned int shaderProgram_yellow = glCreateProgram();
	glAttachShader(shaderProgram_yellow, vertexShader);
	glAttachShader(shaderProgram_yellow, fragmentShader_yellow);
	glLinkProgram(shaderProgram_yellow);

	// Data, buffer, array and elements

	const float orange_triangle[] = {
		-1.0f,  1.0f, 0.0f, // top left
		 1.0f,  1.0f, 0.0f, // top right
		 0.0f,  0.0f, 0.0f, // middle
	};

	const float yellow_triangle[] = {
		 0.0f,  0.0f, 0.0f, // middle
		-1.0f, -1.0f, 0.0f, // bottom left
		 1.0f, -1.0f, 0.0f, // bottom right
	};

	unsigned int VBO_orange, VBO_yellow, VAO_orange, VAO_yellow;

	glGenVertexArrays(1, &VAO_orange);
	glGenBuffers(1, &VBO_orange);
	glBindVertexArray(VAO_orange);
	glBindBuffer(GL_ARRAY_BUFFER, VBO_orange);
	glBufferData(GL_ARRAY_BUFFER, sizeof(orange_triangle), 
		orange_triangle, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
	glEnableVertexAttribArray(0);

	glGenVertexArrays(1, &VAO_yellow);
	glGenBuffers(1, &VBO_yellow);
	glBindVertexArray(VAO_yellow);
	glBindBuffer(GL_ARRAY_BUFFER, VBO_yellow);
	glBufferData(GL_ARRAY_BUFFER, sizeof(yellow_triangle),
		yellow_triangle, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	while (!glfwWindowShouldClose(window))
	{
		proccess_inputs(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram_orange);
		glBindVertexArray(VAO_orange);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glUseProgram(shaderProgram_yellow);
		glBindVertexArray(VAO_yellow);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &VAO_orange);
	glDeleteVertexArrays(1, &VAO_yellow);
	glDeleteBuffers(1, &VBO_orange);
	glDeleteBuffers(1, &VBO_yellow);
	glDeleteProgram(shaderProgram_orange);
	glDeleteProgram(shaderProgram_yellow);

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void proccess_inputs(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
}