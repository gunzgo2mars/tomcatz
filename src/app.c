#include "app.h"
#include "actions.h"
#include "constants.h"
#include "docker_client.h"
#include "models.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>

App *app_new(void) {

  App *app = malloc(sizeof(App));
  if (!app)
    return NULL;

  app->client = docker_client_new();
  if (!app->client) {
    free(app);
    return NULL;
  }

  app->containers = NULL;
  app->selected = 0;
  app->status_message[0] = '\0';

  return app;
}

void app_free(App *app) {
  if (!app)
    return;
  if (app->containers)
    container_list_free(app->containers);
  if (app->client)
    docker_client_free(app->client);
  free(app);
}

static void refresh_data(App *app) {
  if (app->containers) {
    container_list_free(app->containers);
    app->containers = NULL;
  }

  char *json = docker_client_get(app->client, "/containers/json?all=true");
  app->containers = parse_containers_json(json);
  free(json);

  if (app->containers && app->selected >= (int)app->containers->count) {
    app->selected = app->containers->count > 0 ? 0 : 0;
  }
}

static bool has_selection(App *app) {
  return app->containers && app->selected < (int)app->containers->count;
}

void app_run(App *app) {
  if (!app || !app->client)
    return;

  ui_init();

  timeout(800);
  refresh_data(app);

  int ch;
  while (1) {
    ui_draw(stdscr, app->containers, app->selected, app->status_message);

    ch = wgetch(stdscr);
    if (ch == 'q' || ch == 'Q' || ch == 27)
      break;

    // Refresh containers
    if ((ch == 'r' || ch == 'f' || ch == 'R') && !has_selection(app)) {
      refresh_data(app);
      app->status_message[0] = '\0';
      continue;
    }

    if (!has_selection(app))
      continue;

    Container *selected = app->containers->items[app->selected];
    const char *id = selected->id;
    const char *name = selected->name ? selected->name : id;

    if (ch == 's') {

      app->status_message[0] = '\0';
      if (action_start(app->client, id)) {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Started %s", STATUS_OK, name);
      } else {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Failed to start %s", STATUS_ERR, name);
      }
      refresh_data(app);

    } else if (ch == 't') {

      app->status_message[0] = '\0';
      if (action_stop(app->client, id)) {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Stopped %s", STATUS_OK, name);
      } else {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Failed to stop %s", STATUS_ERR, name);
      }
      refresh_data(app);

    } else if (ch == 'R') {

      app->status_message[0] = '\0';
      if (action_restart(app->client, id)) {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Restarted %s", STATUS_OK, name);
      } else {
        snprintf(app->status_message, sizeof(app->status_message),
                 "[%s] Failed to restart %s", STATUS_ERR, name);
      }
      refresh_data(app);

    } else if (ch == 'd' || ch == 'D') {

      if (ui_confirm(CONFIRM_DELETE_TITLE, CONFIRM_DELETE_QUESTION, name)) {
        app->status_message[0] = '\0';
        if (action_remove(app->client, id)) {
          snprintf(app->status_message, sizeof(app->status_message),
                   "[%s] Removed %s", STATUS_OK, name);
        } else {
          snprintf(app->status_message, sizeof(app->status_message),
                   "[%s] Failed to remove %s", STATUS_ERR, name);
        }
        refresh_data(app);
      }

    } else if (ch == KEY_ENTER || ch == '\n' || ch == '\r') {

      action_inspect(app->client, id);
      app->status_message[0] = '\0';

    } else if (ch == KEY_UP || ch == 'k') {
      if (app->selected > 0)
        app->selected--;
    } else if (ch == KEY_DOWN || ch == 'j') {
      if (app->containers && app->selected < (int)app->containers->count - 1)
        app->selected++;
    }
  }

  ui_deinit();
}
