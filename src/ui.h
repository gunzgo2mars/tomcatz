#ifndef UI_H
#define UI_H

#include "models.h"
#include <curses.h>

void ui_init(void);
void ui_deinit(void);
void ui_draw(WINDOW *win, ContainerList *list, int selected,
             const char *status_message);

bool ui_confirm(const char *title, const char *question_format,
                const char *arg);

#endif // UI_H
