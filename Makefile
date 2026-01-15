OBJS = main.cpp src/ponggame.cpp src/pongball.cpp src/pongplayer.cpp

CC = g++

COMPILER_FLAGS = -Iinclude -Wall -Wextra -Werror

LINKER_FLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

OBJ_NAME = CPPong

all : $(OBJS)
	$(CC) $(OBJS) $(COMPILER_FLAGS) $(LINKER_FLAGS) -o $(OBJ_NAME)
