#ifndef APP_H
#define APP_H

#include "docker_client.h"
#include "models.h"
typedef struct App {
  DockerClient *client;
  ContainerList *containers;
  int selected;
  char status_message[256];
} App;

App *app_new(void);
void app_free(App *app);
void app_run(App *app);

#endif // APP_H
