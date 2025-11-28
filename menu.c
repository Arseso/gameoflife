#include "game_of_life.h"

void init_menu(Menu *menu) {
    menu->items[0] = "Новая игра";
    menu->items[1] = "Из конфигурации";
    menu->items[2] = "Выход";
    menu->selected = 0;
}

void draw_menu(Menu *menu) {
    clear();
    
    // Заголовок
    attron(A_BOLD);
    mvprintw(5, WIDTH/2 - 10, "GAME OF LIFE");
    attroff(A_BOLD);
    
    // Элементы меню
    for (int i = 0; i < 3; i++) {
        if (i == menu->selected) {
            attron(A_REVERSE);
        }
        mvprintw(10 + i * 2, WIDTH/2 - 8, "%s", menu->items[i]);
        if (i == menu->selected) {
            attroff(A_REVERSE);
        }
    }
    
    refresh();
}

int handle_menu_input(Menu *menu) {
    int ch = getch();
    
    switch(ch) {
        case KEY_UP:
            menu->selected = (menu->selected - 1 + 3) % 3;
            break;
        case KEY_DOWN:
            menu->selected = (menu->selected + 1) % 3;
            break;
        case '\n': // Enter
            return menu->selected;
        case 'q':
            return 2; // Выход
    }
    return -1;
}