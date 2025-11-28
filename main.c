#include "game_of_life.h"

int main() {
    // Инициализация ncurses
    initscr();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);
    timeout(100);
    
    Menu menu;
    Game game;
    
    init_menu(&menu);
    
    int running = 1;
    while (running) {
        draw_menu(&menu);
        int result = handle_menu_input(&menu);
        
        if (result != -1) {
            switch(result) {
                case 0: // Новая игра
                    init_game(&game);
                    setup_initial_state(&game);
                    if (game.grid[0][0] != -1) { // Проверяем, не отменил ли пользователь
                        // Игровой цикл
                        while (1) {
                            draw_game(&game);
                            handle_game_input(&game);
                            
                            if (!game.running) {
                                break;
                            }
                            
                            update_game(&game);
                            napms(100); // Задержка между поколениями
                        }
                    }
                    break;
                    
                case 1: // Из конфигурации
                    {
                        echo();
                        curs_set(1);
                        
                        clear();
                        mvprintw(10, 10, "Введите путь к файлу конфигурации: ");
                        char filename[MAX_PATH];
                        getstr(filename);
                        
                        noecho();
                        curs_set(0);
                        
                        init_game(&game);
                        if (load_configuration(&game, filename)) {
                            // Игровой цикл
                            while (1) {
                                draw_game(&game);
                                handle_game_input(&game);
                                
                                if (!game.running) {
                                    break;
                                }
                                
                                update_game(&game);
                                napms(100);
                            }
                        } else {
                            clear();
                            mvprintw(10, 10, "Ошибка загрузки файла! Нажмите любую клавишу...");
                            getch();
                        }
                    }
                    break;
                    
                case 2: // Выход
                    running = 0;
                    break;
            }
        }
    }
    
    endwin();
    return 0;
}