#include "ui.h"
#include "constants.h"
#include "models.h"
#include <ncurses.h>
#include <stdio.h>
#include <string.h>

void ui_init(void) {

  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  if (has_colors()) {

    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);
    init_pair(2, COLOR_RED, COLOR_BLACK);
  }
}

void ui_deinit(void) {
  curs_set(1);
  endwin();
}

bool ui_confirm(const char *title, const char *question_format,
                const char *arg) {
  WINDOW *win = newwin(7, 60, LINES / 2 - 3, COLS / 2 - 30);
  box(win, 0, 0);
  mvwprintw(win, 0, 2, "%s", title);

  char question[200];
  snprintf(question, sizeof(question), question_format, arg);
  mvwprintw(win, 3, 2, "%s", question);
  mvwprintw(win, 5, 2, "Press y / n");

  wrefresh(win);

  int ch;
  while (1) {
    ch = wgetch(win);
    if (ch == 'y' || ch == 'Y') {
      delwin(win);
      return true;
    }
    if (ch == 'n' || ch == 'N' || ch == 27) {
      delwin(win);
      return false;
    }
  }
}

void ui_draw(WINDOW *win, ContainerList *list, int selected,
             const char *status_message) {

  werase(win);
  box(win, 0, 0);
  mvwprintw(win, 0, 2, HEADER_TITLE);

  if (!list || list->count == 0) {
    mvwprintw(win, 2, 2, "%s", NO_CONTAINERS_MESSAGE);
    wrefresh(win);
    return;
  }

  int y = 2;
  int max_rows = getmaxy(win) - 6;

  for (size_t i = 0; i < list->count && (int)i < max_rows; i++) {
    Container *c = list->items[i];
    if ((int)i == selected)
      wattron(win, A_REVERSE);

    char short_id[13] = "?????????????";
    if (c->id)
      strncpy(short_id, c->id, 12);

    int pair = (c->state && strcmp(c->state, "running") == 0) ? 1 : 2;
    if (has_colors())
      wattron(win, COLOR_PAIR(pair));

    mvwprintw(win, y, 2, "%-12s %-28s %-20s %-10s %s", short_id,
              c->name ? c->name : "-", c->image ? c->image : "-",
              c->state ? c->state : "-", c->status ? c->status : "-");

    if (has_colors())
      wattroff(win, COLOR_PAIR(pair));

    if ((int)i == selected)
      wattroff(win, A_REVERSE);

    y++;
  }

  mvwprintw(win, getmaxy(win) - 2, 2, "Total: %zu containers | %s", list->count,
            FOOTER_HELP);
  mvwprintw(win, getmaxy(win) - 2, 2, "%s", FOOTER_ACTIONS);

  if (status_message && *status_message) {
    int color = (strncmp(status_message, "[OK]", 2) == 0) ? 1 : 2;
    if (has_colors())
      wattron(win, COLOR_PAIR(color) | A_BOLD);
    mvwprintw(win, getmaxy(win) - 1, 2, "%s", status_message);
    if (has_colors())
      wattroff(win, COLOR_PAIR(color) | A_BOLD);
  }

  wrefresh(win);
}
