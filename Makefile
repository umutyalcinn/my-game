BUILD_FOLDER=build/

CC=gcc

LDFLAGS=-L$(BUILD_FOLDER)glfw/src
LIBS=-lglfw3 \
	 -lm

CFLAGS=-I./vendor/glad/include \
	   -I./vendor/glfw-3.4/include \
	   -I./vendor/cglm-0.9.6/include \
	   -Wall -Wextra \
	   -std=c99

SOURCES=main.c \
		vendor/glad/src/glad.c \
		utils.c \
		shader.c \
		texture.c
OUT=$(BUILD_FOLDER)main


$(BUILD_FOLDER)glfw/src/libglfw3.a: build
	cmake -S vendor/glfw-3.4 -B $(BUILD_FOLDER)glfw -D BUILD_SHARED_LIBS=OFF
	cd $(BUILD_FOLDER)glfw && make

build:
	mkdir -p $(BUILD_FOLDER)

main: build $(BUILD_FOLDER)glfw/src/libglfw3.a main.c
	$(CC) -o $(OUT) $(SOURCES) $(INCLUDE_DIRS) $(LIBS) $(CFLAGS) $(LDFLAGS)

all: main

run: all
	./$(OUT)
