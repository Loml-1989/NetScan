#include <ncurses.h>

int main()
{
    initscr();
    noecho();
    curs_set(0);
    mvprintw(2, 4, "Hello Test");
    refresh();
    getch();
    endwin();
    return 0;
}
