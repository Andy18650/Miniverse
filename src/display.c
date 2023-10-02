#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <display.h>

static GLFWwindow* mainWindow;
static int framecount;

int initDisplay(){
    glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

    const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	
	int windowWidth = mode->width/2;
	int windowHeight = mode->height/2;
	
	mainWindow =glfwCreateWindow(windowWidth,windowHeight,"TerraSynth A0.0.1",0,0);
	if (mainWindow == NULL)
	{
		printf("Failed to create GLFW window");
		glfwTerminate();
		return -1;
	}
	
	glfwMakeContextCurrent(mainWindow);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		printf("Failed to initialize GLAD");
		return -1;
	}

	glfwSetWindowPos(mainWindow,windowWidth/2,windowHeight/2);
	framecount = 0;
    return 0;
}

int updateDisplay(){
	framecount+=1;
	glfwPollEvents();
	glfwSwapBuffers(mainWindow);
	return 0;
}

int closeDisplay(){
	glfwTerminate();
	return 0;
}

int isCloseRequested(){
	return glfwWindowShouldClose(mainWindow);
}