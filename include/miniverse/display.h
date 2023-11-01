#ifndef __display_h_
#define __display_h_

typedef struct controls
{
	int wState;
	int aState;
	int sState;
	int dState;
    int spaceState;
    int lShiftState;
    double mouseX;
    double mouseY;
} controls;

int initDisplay();

int updateDisplay();

int closeDisplay();

int isCloseRequested();

float getRatio();

void closeWindow();

double getTime();
#endif