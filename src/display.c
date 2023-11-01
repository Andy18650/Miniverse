#include <stdio.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "miniverse/display.h"

#include <time.h>

static GLFWwindow* mainWindow;
static GLFWmonitor* mainMonitor;
static int framecount,lastFrameCount;
static int windowWidth,windowHeight;
static double startTime;
static int seconds = 0;

double deltaT;

controls keyState;


void myWindowPosCallback(GLFWwindow* window, int xpos, int ypos){
	// printf("Window moved! New position: %d,%d\n",xpos,ypos);
}

void myWindowSizeCallback(GLFWwindow* window, int width, int height){
	windowWidth = width;
	windowHeight = height;
	glViewport(0,0,width,height);
	// printf("Window resized! New size: %dx%d\n",width,height);
}

void myWindowCloseCallback(GLFWwindow* window){
	// printf("Window closed!\n");
}

void myWindowRefreshCallback(GLFWwindow* window){
	// printf("Window refreshed!\n");
}

void myWindowFocusCallback(GLFWwindow* window, int focused){
	// if(focused) printf("Window is focused!\n");
	// else printf("Window loses focus!\n");
}

void myWindowIconifyCallback(GLFWwindow* window, int iconified){
	// if(iconified) printf("Window is iconified!\n");
	// else printf("Window is de-inconified!?\n");
}

void myWindowMaximizeCallback(GLFWwindow* window, int maximized){
	// if(maximized) printf("Window is maximized!\n");
	// else printf("Window is de-maximized!\n");
}

void myFramebufferSizeCallback(GLFWwindow* window, int width, int height){
	// printf("Framebuffer resized! New size: %dx%d\n",width,height);
}

void myWindowContentScaleCallback(GLFWwindow* window, float xscale, float yscale){
	printf("Window scale changed! New scale: %f,%f\n",xscale,yscale);
}

static void myCursorPositionCallback(GLFWwindow* window, double xpos, double ypos){
	static double lastx,lasty;
	// printf("x:%f,y:%f\n",xpos-lastx,ypos-lasty);
	lastx = xpos;
	lasty = ypos;
	keyState.mouseX = xpos;
	keyState.mouseY = ypos;
}


static void myErrorCallback(int error, const char* description)
{
    fprintf(stderr, "Error: %s\n", description);
}

static int stopTime;
static int fullScreen = 0;

static void myKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GLFW_TRUE);
	if (key == GLFW_KEY_Q && action == GLFW_PRESS)
        stopTime = 1;
	if (key == GLFW_KEY_Q && action == GLFW_RELEASE)
        stopTime = 0;
	if (key == GLFW_KEY_W && action == GLFW_PRESS)
        keyState.wState = 1;
	if (key == GLFW_KEY_W && action == GLFW_RELEASE)
		keyState.wState = 0;
	if (key == GLFW_KEY_A && action == GLFW_PRESS)
        keyState.aState = 1;
	if (key == GLFW_KEY_A && action == GLFW_RELEASE)
		keyState.aState = 0;
	if (key == GLFW_KEY_S && action == GLFW_PRESS)
        keyState.sState = 1;
	if (key == GLFW_KEY_S && action == GLFW_RELEASE)
		keyState.sState = 0;	
	if (key == GLFW_KEY_D && action == GLFW_PRESS)
        keyState.dState = 1;
	if (key == GLFW_KEY_D && action == GLFW_RELEASE)
		keyState.dState = 0;
	if (key == GLFW_KEY_LEFT_SHIFT && action == GLFW_PRESS)
        keyState.lShiftState = 1;
	if (key == GLFW_KEY_LEFT_SHIFT && action == GLFW_RELEASE)
		keyState.lShiftState = 0;
	if (key == GLFW_KEY_SPACE && action == GLFW_PRESS)
        keyState.spaceState = 1;
	if (key == GLFW_KEY_SPACE && action == GLFW_RELEASE)
		keyState.spaceState = 0;
	if (key == GLFW_KEY_F11 && action == GLFW_PRESS)
        fullScreen = !fullScreen;
		if(fullScreen){
			glfwSetWindowMonitor(mainWindow,mainMonitor,0,0,2560,1440,165);
		}else{
			    const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
				windowWidth = mode->width/2;
				windowHeight = mode->height/2;
			glfwSetWindowMonitor(mainWindow,NULL,windowWidth/2,windowHeight/2,windowWidth,windowHeight,165);
		}
	
}


int initDisplay(){

	glfwSetErrorCallback(myErrorCallback);
	
    if(!glfwInit()){
		printf("Failed to initialize GLFW");
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

    const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	
	windowWidth = mode->width/2;
	windowHeight = mode->height/2;

	mainMonitor = glfwGetPrimaryMonitor();
	
	mainWindow =glfwCreateWindow(windowWidth,windowHeight,"Miniverse A0.0.1",0,0);
	if (mainWindow == NULL)
	{
		printf("Failed to create GLFW window\n");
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

	glfwSetInputMode(mainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPos(mainWindow, 0, 0);

	glfwSetKeyCallback(mainWindow, myKeyCallback);
	glfwSetCursorPosCallback(mainWindow, myCursorPositionCallback);

    glfwSwapInterval(1);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		printf("Failed to initialize GLAD\n");
		return -1;
	}

	glfwSetWindowPos(mainWindow,windowWidth/2,windowHeight/2);
	framecount = 0;
	startTime = glfwGetTime();
    return 0;
}

int updateDisplay(){
	static time_t currentTime=0;
	static double lastTime=0;
	framecount+=1;
	glfwPollEvents();
	glfwSwapBuffers(mainWindow);
	deltaT =glfwGetTime()-lastTime;
	lastTime = glfwGetTime();
	if(currentTime!=time(NULL)){
		currentTime = time(NULL);
		printf("FPS: %d\n",framecount-lastFrameCount);
		seconds+=1;
		if(seconds==3){					//discard the first three seconds because fps is unreliable
			printf("framecount:%d\n",framecount);
			framecount = 0;
		}
		lastFrameCount = framecount;
	}
	return 0;
}

int closeDisplay(){
	double averagefps=(double)lastFrameCount/(seconds-3);//use lastframecount to make sure counting whole seconds
	printf("average framerate:%f\n",averagefps);
	glfwTerminate();
	return 0;
}

int isCloseRequested(){
	return glfwWindowShouldClose(mainWindow);
}

float getRatio(){
    int width, height;
	glfwGetFramebufferSize(mainWindow, &width, &height);
    return width / (float) height;
}

void closeWindow(){
	glfwSetWindowShouldClose(mainWindow,1);
}

double getTime(){
	static double timestop;
	if(!stopTime){
		timestop = glfwGetTime();
	}
	return timestop-startTime;
}