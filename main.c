#include <stdio.h>

#include <GL/gl.h>
#include <GLFW/glfw3.h>

int main(){
	printf("Hello, world!\n");
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
	

	
	const GLFWvidmode * mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
	
	int windowWidth = mode->width/2;
	int windowHeight = mode->height/2;
	
	GLFWwindow* mainWindow =glfwCreateWindow(windowWidth,windowHeight,"TerraSynth A0.0.1",0,0);
	glfwSetWindowPos(mainWindow,windowWidth/2,windowHeight/2);
	int framecount=0;
	while (!glfwWindowShouldClose(mainWindow))
	{
		printf("%d\n",framecount++);
		framecount+=1;
		glfwPollEvents();
		glfwSwapBuffers(mainWindow);
	}
	glfwTerminate();
}
