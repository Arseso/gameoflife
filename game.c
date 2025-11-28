#include "game_of_life.h"

void init_game(Game *game) {
    clear_grid(game);
    game->running = 1;
}

void clear_grid(Game *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            game->grid[y][x] = 0;
            game->temp_grid[y][x] = 0;
        }
    }
}

void draw_game(Game *game) {
    clear();
    
    // Рисуем границы
    for (int x = 0; x < WIDTH; x++) {
        mvaddch(0, x, '-');
        mvaddch(HEIGHT - 1, x, '-');
    }
    for (int y = 0; y < HEIGHT; y++) {
        mvaddch(y, 0, '|');
        mvaddch(y, WIDTH - 1, '|');
    }
    
    // Рисуем живые клетки
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            if (game->grid[y][x]) {
                mvaddch(y, x, '*');
            }
        }
    }
    
    // Инструкции
    mvprintw(HEIGHT + 1, 0, "Пробел: пауза/продолжить | R: сброс | Q: выход в меню");
    
    refresh();
}

int count_neighbors(Game *game, int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            
            int nx = x + dx;
            int ny = y + dy;
            
            if (nx >= 1 && nx < WIDTH - 1 && ny >= 1 && ny < HEIGHT - 1) {
                count += game->grid[ny][nx];
            }
        }
    }
    return count;
}

void update_game(Game *game) {
    // Копируем текущее состояние во временную сетку
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            game->temp_grid[y][x] = game->grid[y][x];
        }
    }
    
    // Применяем правила игры
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            int neighbors = count_neighbors(game, x, y);
            
            if (game->grid[y][x]) {
                // Клетка жива
                if (neighbors < 2 || neighbors > 3) {
                    game->temp_grid[y][x] = 0; // Умирает
                }
            } else {
                // Клетка мертва
                if (neighbors == 3) {
                    game->temp_grid[y][x] = 1; // Рождается
                }
            }
        }
    }
    
    // Копируем обновленное состояние обратно
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            game->grid[y][x] = game->temp_grid[y][x];
        }
    }
}

void handle_game_input(Game *game) {
    int ch = getch();
    
    switch(ch) {
        case ' ':
            game->running = !game->running;
            break;
        case 'q':
        case 'Q':
            game->running = 0;
            break;
        case 'r':
        case 'R':
            clear_grid(game);
            break;
    }
}

int load_configuration(Game *game, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return 0;
    }
    
    clear_grid(game);
    
    char line[WIDTH + 2];
    int y = 1;
    
    while (fgets(line, sizeof(line), file) && y < HEIGHT - 1) {
        for (int x = 1; x < WIDTH - 1 && x < (int)strlen(line); x++) {
            if (line[x - 1] == '*' || line[x - 1] == '1') {
                game->grid[y][x] = 1;
            }
        }
        y++;
    }
    
    fclose(file);
    return 1;
}

void setup_initial_state(Game *game) {
    clear();
    mvprintw(0, 0, "Установите начальное состояние. Кликните по клеткам чтобы оживить их.");
    mvprintw(1, 0, "Нажмите Enter чтобы начать игру, Q чтобы выйти в меню.");
    
    int cursor_x = WIDTH / 2;
    int cursor_y = HEIGHT / 2;
    int running = 1;
    
    while (running) {
        clear_grid(game);
        
        // Рисуем границы и инструкции
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(3, x, '-');
            mvaddch(HEIGHT + 2, x, '-');
        }
        for (int y = 3; y < HEIGHT + 3; y++) {
            mvaddch(y, 0, '|');
            mvaddch(y, WIDTH - 1, '|');
        }
        
        mvprintw(HEIGHT + 4, 0, "Стрелки: перемещение | Пробел: установить/убрать клетку | Enter: начать | Q: выход");
        
        // Рисуем сетку
        for (int y = 4; y < HEIGHT + 2; y++) {
            for (int x = 1; x < WIDTH - 1; x++) {
                if (game->grid[y - 4][x]) {
                    mvaddch(y, x, '*');
                }
            }
        }
        
        // Рисуем курсор
        mvaddch(cursor_y + 4, cursor_x, 'X');
        
        refresh();
        
        int ch = getch();
        switch(ch) {
            case KEY_UP:
                if (cursor_y > 0) cursor_y--;
                break;
            case KEY_DOWN:
                if (cursor_y < HEIGHT - 1) cursor_y--;
                break;
            case KEY_LEFT:
                if (cursor_x > 1) cursor_x--;
                break;
            case KEY_RIGHT:
                if (cursor_x < WIDTH - 2) cursor_x++;
                break;
            case ' ':
                game->grid[cursor_y][cursor_x] = !game->grid[cursor_y][cursor_x];
                break;
            case '\n':
                running = 0;
                break;
            case 'q':
            case 'Q':
                clear_grid(game);
                running = 0;
                break;
        }
    }
}