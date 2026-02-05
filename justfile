alias gl := build_gl
alias all := build_all

BASE_FLAGS := "-march=native -mtune=native -DNDEBUG -flto=auto -fuse-linker-plugin -fomit-frame-pointer"
MATH_FLAGS := "-fno-trapping-math -funsafe-math-optimizations"
UNWIND_FLAGS := "-fno-unwind-tables -fno-asynchronous-unwind-tables"

CFLAGS := "-O3 {{BASE_FLAGS}} {{MATH_FLAGS}} {{UNWIND_FLAGS}}"
GLFLAGS := "{{CFLAGS}} -ffast-math -fno-delete-null-pointer-checks"

LDFLAGS := "-flto=auto -fuse-linker-plugin"

default: build_all clean

build_all: build_gl build
    g++ {{LDFLAGS}} glad.o program.o -Iinclude -lglfw -lGL -ldl -o main

build_gl:
    echo Building GLAD with flags {{GLFLAGS}}
    g++ {{GLFLAGS}} lib/glad.c -Iinclude -lglfw -lGL -ldl -c -o glad.o

build:
    echo Building with flags {{CFLAGS}}
    g++ {{CFLAGS}} src/render.cpp src/main.cpp -Iinclude -lglfw -lGL -ldl -c
    g++ {{CFLAGS}} src/shapes.cpp -O3 -Iinclude -lglfw -lGL -ldl -c
    g++ -r render.o main.o shapes.o -o program.o

clean:
    rm -f *.o
