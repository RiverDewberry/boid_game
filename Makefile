SRC=./src/*.c ./src/entities/*.c ./src/weapons/*.c
INCLUDE=./src/
CC=gcc
CFLAGS=-Wall -O3
NAME=boid_game
LIBS=-lraylib -lGL -lm -lpthread -ldl -lrt -lX11

.PHONY: all
all: clean build run

.PHONY: build
build:
	mkdir ./build
	cp -r assets build
	$(CC) $(SRC) -I $(INCLUDE) $(CFLAGS) $(LIBS) -o ./build/$(NAME)

debug:
	mkdir ./build
	cp -r assets build
	$(CC) $(SRC) -I $(INCLUDE) -g -Wall $(LIBS) -o ./build/$(NAME)

.PHONY: clean
clean:
	rm -rf ./build

.PHONY: run
run:
	./build/$(NAME)

.PHONY: web
web:
	rm -rf webbuild
	mkdir webbuild
	cp -r assets webbuild
	emcc -o webbuild/index.html ${SRC} -Os -Wall ./libraylib.web.a -I. -I./raylib.h -L. -L./libraylib.web.a -s USE_GLFW=3 -s ASYNCIFY --shell-file ./minshell.html -DPLATFORM_WEB --embed-file assets
	rm -f webgame.zip
	zip webgame.zip ./webbuild/*
