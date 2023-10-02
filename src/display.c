#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <display.h>

static GLFWwindow* mainWindow;
static int framecount;
static int windowWidth,windowHeight;

void myWindowPosCallback(GLFWwindow* window, int xpos, int ypos){
	printf("Window moved! New position: %d,%d\n",xpos,ypos);
}

void myWindowSizeCallback(GLFWwindow* window, int width, int height){
	windowWidth = width;
	windowHeight = height;

	glViewport(0,0,width,height);
	printf("Window resized! New size: %dx%d\n",width,height);
}

void myWindowCloseCallback(GLFWwindow* window){
	printf("Windows closed!\n");
}

void myWindowRefreshCallback(GLFWwindow* window){
	printf("Window refreshed!\n");
}

void myWindowFocusCallback(GLFWwindow* window, int focused){
	if(focused) printf("Window is focused!\n");
	else printf("Window loses focus!\n");
}

void myWindowIconifyCallback(GLFWwindow* window, int iconified){
	if(iconified) printf("Window is iconified!\n");
	else printf("Window is de-inconified!?\n");
}

void myWindowMaximizeCallback(GLFWwindow* window, int maximized){
	if(maximized) printf("Window is maximized!\n");
	else printf("Window is de-maximized!\n");
}

void myFramebufferSizeCallback(GLFWwindow* window, int width, int height){
	printf("Framebuffer resized! New size: %dx%d\n",width,height);
}

void myWindowContentScaleCallback(GLFWwindow* window, float xscale, float yscale){
	printf("Window scale changed! New scale: %f,%f\n",xscale,yscale);
}


int initDisplay(){
    glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

    const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	
	windowWidth = mode->width/2;
	windowHeight = mode->height/2;
	
	mainWindow =glfwCreateWindow(windowWidth,windowHeight,"TerraSynth A0.0.1",0,0);
	if (mainWindow == NULL)
	{
		printf("Failed to create GLFW window");
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(mainWindow);

	glfwSetWindowPosCallback(mainWindow,myWindowPosCallback);
	glfwSetWindowSizeCallback(mainWindow,myWindowSizeCallback);
	glfwSetWindowCloseCallback(mainWindow,myWindowCloseCallback);
	glfwSetWindowRefreshCallback(mainWindow,myWindowRefreshCallback);
	glfwSetWindowFocusCallback(mainWindow,myWindowFocusCallback);
	glfwSetWindowIconifyCallback(mainWindow,myWindowIconifyCallback);
	glfwSetWindowMaximizeCallback(mainWindow,myWindowMaximizeCallback);
	glfwSetFramebufferSizeCallback(mainWindow,myFramebufferSizeCallback);
	glfwSetWindowContentScaleCallback(mainWindow,myWindowContentScaleCallback);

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