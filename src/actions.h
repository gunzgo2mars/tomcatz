#ifndef ACTIONS_H
#define ACTIONS_H

#include "docker_client.h"
#include "models.h"
#include <stdbool.h>

bool action_start(DockerClient *client, const char *id);
bool action_stop(DockerClient *client, const char *id);
bool action_restart(DockerClient *client, const char *id);
bool action_remove(DockerClient *client, const char *id);
void action_inspect(DockerClient *client, const char *id);

#endif // ACTIONS_H
