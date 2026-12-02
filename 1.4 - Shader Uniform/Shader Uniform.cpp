
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

const char* vertShaderPath = "vertex_shader.vert";
const char* fragShaderPath = "fragment_shader.frag";

std::string loadShader(const char* path);
void framebuffer_size_callback(GLFWwindow*, int width, int height);
void proccess_inputs(GLFWwindow* window);

int main()
{
	// 1. GLFW Initialization and window hints

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// 2. Window initialization

	GLFWwindow* window = glfwCreateWindow(
		WIDTH, HEIGHT, "Shader Uniform", NULL, NULL
	);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window\n" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	// 3. GLAD verification

	if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD\n" << std::endl;
		return -1;
	}

	// 3.5 Set viewport and resize callback function

	glViewport(0, 0, WIDTH, HEIGHT);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// 4. Shader compiling

	std::string vertShaderCode = loadShader(vertShaderPath);
	std::string fragShaderCode = loadShader(fragShaderPath);

	const char* vertShaderSource = vertShaderCode.c_str();
	const char* fragShaderSource = fragShaderCode.c_str();

	unsigned int vertShader = glCreateShader(GL_VERTEX_SHADER);
	unsigned int fragShader = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(vertShader, 1, &vertShaderSource, NULL);
	glShaderSource(fragShader, 1, &fragShaderSource, NULL);

	unsigned int shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertShader);
	glAttachShader(shaderProgram, fragShader);
	glLinkProgram(shaderProgram);

	glDeleteShader(vertShader);
	glDeleteShader(fragShader);

	// 5. Vertices, buffers, etc

	const float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		 0.5f, -0.5f, 0.0f,
		 0.0f,  0.5f, 0.0f,
	};

	unsigned int VAO, VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*) 0);
	glEnableVertexAttribArray(0);

	// 6. Render Loop

	while (!glfwWindowShouldClose(window))
	{
		proccess_inputs(window);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);

		float timeValue = glfwGetTime();
		float greenValue = (sin(timeValue) / 2.0f) + 0.5f;
		// All you need to supply is the program and the uniform name.
		// This stores the location!
		int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");

		// Note that finding the uniform location does not require using the
		// shader program first, but updating it does, because it sets the
		// uniform on the currently active shader program.
		glUniform4f(vertexColorLocation, 0.0f, greenValue, 0.0f, 1.0f);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// 7. De-allocate resources and terminate

	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
	glDeleteProgram(shaderProgram);

	glfwTerminate();
	return 0;
}

std::string loadShader(const char* path)
{
	std::ifstream file(path);
	std::stringstream buffer;

	if (!file.is_open())
	{
		std::cerr << "Failed to open the shader: " << path << std::endl;
		return "";
	}

	buffer << file.rdbuf();

	return buffer.str();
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