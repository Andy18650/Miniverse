SHELL=powershell.exe
.SHELLFLAGS = -Command
.DELETE_ON_ERROR:
IDIR =./include
CC=gcc
CFLAGS=-I$(IDIR) -L$(LDIR)

ODIR=obj
LDIR =./lib
SDIR =./src

LIBS=-lglfw3dll

_DEPS = display.h linmath.h glad/glad.h GLFW/glfw3.h testground.h
DEPS = $(patsubst %,$(IDIR)/%,$(_DEPS))

_OBJ = main.o glad.o display.o testground.o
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