#ifndef GAME_OF_LIFE_H
#define GAME_OF_LIFE_H

#include <curses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_PATH 256

// Структура для меню
typedef struct {
    char *items[3];
    int selected;
} Menu;

// Структура для игры
typedef struct {
    int grid[HEIGHT][WIDTH];
    int temp_grid[HEIGHT][WIDTH];
    int running;
} Game;

// Функции меню
void init_menu(Menu *menu);
void draw_menu(Menu *menu);
int handle_menu_input(Menu *menu);

// Функции игры
void init_game(Game *game);
void draw_game(Game *game);
void update_game(Game *game);
int count_neighbors(Game *game, int x, int y);
void handle_game_input(Game *game);

// Вспомогательные функции
void clear_grid(Game *game);
int load_configuration(Game *game, const char *filename);
void setup_initial_state(Game *game);

#endif