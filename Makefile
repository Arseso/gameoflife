CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -ID:/Programs/msys/mingw64/include # delete last arg to run
LIBS = -lncurses
SOURCES = main.c menu.c game.c
OBJECTS = $(SOURCES:.c=.o)
TARGET = game_of_life.exe

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LIBS)

%.o: %.c game_of_life.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean