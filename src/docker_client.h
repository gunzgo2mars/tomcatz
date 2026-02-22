#ifndef DOCKER_CLIENT_H
#define DOCKER_CLIENT_H

#include <stdbool.h>

typedef struct DockerClient DockerClient;

DockerClient *docker_client_new(void);
void docker_client_free(DockerClient *client);
char *docker_client_get(DockerClient *client, const char *endpoint);

bool docker_client_post_action(DockerClient *client, const char *endpoint,
                               const char *body);
bool docker_client_delete_action(DockerClient *client, const char *endpoint);

#endif // DOCKER_CLIENT_H
