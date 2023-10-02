#include <stdio.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <display.h>

int main(){
	
	printf("Hello, world!\n");

	if(initDisplay()==-1){
		printf("display initialization failed!\n");
		return -1;
	}
	
	
	while (!isCloseRequested())
	{
		glClearColor(1,1,1,1);
		glClear(GL_COLOR_BUFFER_BIT);
		updateDisplay();
	}
	closeDisplay();
}
