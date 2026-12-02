
#include <glad/glad.h> // Include GLAD first.
#include <GLFW/glfw3.h>

#include <iostream>

constexpr int WIDTH = 800;
constexpr int HEIGHT = 600;

// Forward declaration (prototype)
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void proccessInput(GLFWwindow* window);

int main()
{
	// 1. Initialize GLFW
	// 2. Window Hints
	// 3. Create window and check success
	// 4. Make context current
	// 5. Load GLAD
	// 6. Set viewport and its callback
	// 7. Render Loop
	//		7.1. Handle input
	//		7.2. Rendering commands
	//		7.3. Check and call events
	//		7.4. Swap the buffers
	// 8. Terminate

	// Initialize GLFW
	glfwInit();

	// Ensures version 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

	// Explicits the use of the core-profile
	// So, get access to less features, without backwards-compatible
	// features you don't need (since you force same version or better).
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create window, then check it was successful.
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "LearnOpenGL", NULL, NULL);

	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	// Make the context current
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		// Why don't terminate?
		return -1;
	}

	// Origin location (LOWER left corner) and axis' sizes (equal to window size).
	// Note that proccessed coordinates range from -1 to 1.
	// So (-0.5, 0.5) -> (1/4 * 800, 3/4 * 600) -> (200, 450)
	glViewport(0, 0, WIDTH, HEIGHT);

	// Because of the transformation, when window is resized, so should viewport.
	// For that, register a callback function, called when window is resized.
	// This function is initiated outside main.
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	// Render Loop!
	while (!glfwWindowShouldClose(window))
	{
		// 1. input
		// 2. rendering commands
		// 3. check and call events
		// 4. swap the buffers

		proccessInput(window);

		// Specify what color to clear the screen with
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);

		// Clears one of the three buffer bits to clear.
		// COLOR, DEPTH and STENCIL are the buffer bits.
		glClear(GL_COLOR_BUFFER_BIT);

		// Check if events were triggered, updates window state and call 
		// corresponding functions, which we can register via callback methods.
		glfwPollEvents();

		// Swaps the 2D color buffer, containing color data for all pixels in the window. 
		// windowed applications apply double buffer for rendering.
		// The front is the final output, what is shown in the screen,
		// while rendering draws on the back buffer.
		// Once rendering is finished, the buffers are swaped.
		// V-Sync on makes the swap wait before the front buffer is completely scanned.
		// The pause is called Vertical Blanking Interval or V-Blank
		// V-Sync off may cause screen tearing.
		glfwSwapBuffers(window);
	}

	glfwTerminate();
	return 0;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void proccessInput(GLFWwindow* window)
{
	// If isn't pressed, returns GLFW_RELEASE
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);
}