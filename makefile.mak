SHELL=powershell.exe
.SHELLFLAGS = -Command
.DELETE_ON_ERROR:
IDIR =./include
CC=gcc
CFLAGS=-I$(IDIR) -L$(LDIR) -g

ODIR=obj
LDIR =./lib
SDIR =./src

LIBS=-lglfw3dll

_DEPS = miniverse/display.h miniverse/world.h linmath.h glad/glad.h GLFW/glfw3.h miniverse/renderer.h miniverse/camera.h miniverse/chunk.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))

_OBJ = main.o glad.o display.o world.o renderer.o camera.o chunk.o
OBJ = $(patsubst %,$(ODIR)/%,$(_OBJ))

main: $(OBJ)
	$(CC) -o $@ $^ $(CFLAGS) $(LIBS)

run: main
	./main

obj/%.o: $(SDIR)/%.c $(DEPS)
	$(CC) -c -o $@ $< $(CFLAGS)

.PHONY: clean

clean:
	rm $(ODIR)/*.o
	rm main.exe