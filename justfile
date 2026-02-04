alias gl := build_gl
alias all := build_all

CFLAGS := "-O2"
GLFLAGS := ""
LDFLAGS := ""

default: build_all clean

build_all: build_gl build
    g++ {{LDFLAGS}} glad.o program.o -Iinclude -lglfw -lGL -ldl -o main

build_gl:
    g++ {{GLFLAGS}} lib/glad.c -Iinclude -lglfw -lGL -ldl -c -o glad.o

build:
    g++ {{CFLAGS}} src/render.cpp src/main.cpp -Iinclude -lglfw -lGL -ldl -c
    g++ -r render.o main.o -o program.o

clean:
    rm -f *.o
