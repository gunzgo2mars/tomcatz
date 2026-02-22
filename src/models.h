#ifndef MODELS_H
#define MODELS_H

#include <stddef.h>

typedef struct Container {
  char *id;
  char *name;
  char *image;
  char *state;
  char *status;
} Container;

typedef struct {
  Container **items;
  size_t count;
  size_t capacity;
} ContainerList;

ContainerList *container_list_new(void);
void container_list_free(ContainerList *list);
ContainerList *parse_containers_json(const char *json_str);

#endif
