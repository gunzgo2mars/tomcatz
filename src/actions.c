#include "actions.h"
#include "cJSON.h"
#include "constants.h"
#include "docker_client.h"
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool action_start(DockerClient *client, const char *id) {
  char endpoint[100];
  snprintf(endpoint, sizeof(endpoint), "/containers/%s/start", id);
  return docker_client_post_action(client, endpoint, NULL);
}

bool action_stop(DockerClient *client, const char *id) {
  char endpoint[100];
  snprintf(endpoint, sizeof(endpoint), "/containers/%s/stop", id);
  return docker_client_post_action(client, endpoint, NULL);
}

bool action_restart(DockerClient *client, const char *id) {
  char endpoint[100];
  snprintf(endpoint, sizeof(endpoint), "/containers/%s/restart", id);
  return docker_client_post_action(client, endpoint, NULL);
}

bool action_remove(DockerClient *client, const char *id) {
  char endpoint[120];
  snprintf(endpoint, sizeof(endpoint), "/containers/%s?force=true", id);
  return docker_client_delete_action(client, endpoint);
}

void action_inspect(DockerClient *client, const char *id) {

  if (!id)
    return;

  char endpoint[100];
  snprintf(endpoint, sizeof(endpoint), "/containers/%s/json", id);
  char *json = docker_client_get(client, endpoint);
  if (!json) {

    WINDOW *err = newwin(5, 60, LINES / 2 - 2, COLS / 2 - 30);
    box(err, 0, 0);
    mvwprintw(err, 2, 2, "Failed to fetch inspect data");
    mvwprintw(err, 3, 2, "Press any key...");
    wrefresh(err);
    wgetch(err);
    delwin(err);
    return;
  }

  cJSON *root = cJSON_Parse(json);
  if (!root) {
    free(json);
    return;
  }

  WINDOW *modal = newwin(22, 90, (LINES - 22) / 2, (COLS - 90) / 2);
  box(modal, 0, 0);
  mvwprintw(modal, 0, 2, "%s", INSPECT_TITLE);

  int y = 2;
  mvwprintw(modal, y++, 2, "ID     : %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "Id")) ?: "-");
  mvwprintw(modal, y++, 2, "Name   : %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "Name")) ?: "-");
  mvwprintw(modal, y++, 2, "Image  : %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "Image")) ?: "-");
  mvwprintw(modal, y++, 2, "State  : %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "State")) ?: "-");
  mvwprintw(modal, y++, 2, "Running: %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "Status")) ? "YES"
                                                                      : "NO");
  mvwprintw(modal, y++, 2, "PID    : %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(root, "Pid")));

  cJSON *config = cJSON_GetObjectItem(root, "Config");
  mvwprintw(modal, y++, 2, "Command: %s",
            cJSON_GetStringValue(cJSON_GetObjectItem(config, "Cmd")) ?: "-");

  mvwprintw(modal, y + 1, 2, "Press any key to close");

  wrefresh(modal);
  wgetch(modal);
  delwin(modal);

  cJSON_Delete(root);
  free(json);
}
