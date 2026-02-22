#include "models.h"
#include "cJSON.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *strdup_or_null(const char *s) { return s ? strdup(s) : NULL; }

ContainerList *container_list_new(void) {

  ContainerList *list = malloc(sizeof(ContainerList));
  if (!list)
    return NULL;
  list->items = NULL;
  list->count = 0;
  list->capacity = 0;
  return list;
}

void container_free(Container *c) {
  if (!c)
    return;
  free(c->id);
  free(c->name);
  free(c->image);
  free(c->state);
  free(c->status);
  free(c);
}

void container_list_free(ContainerList *list) {
  if (!list)
    return;
  for (size_t i = 0; i < list->count; i++)
    container_free(list->items[i]);
  free(list->items);
  free(list);
}

ContainerList *parse_containers_json(const char *json_str) {
  if (!json_str)
    return NULL;
  cJSON *root = cJSON_Parse(json_str);
  if (!root || !cJSON_IsArray(root)) {
    if (root)
      cJSON_Delete(root);
    return NULL;
  }

  ContainerList *list = container_list_new();
  if (!list) {
    cJSON_Delete(root);
    return NULL;
  }

  size_t n = cJSON_GetArraySize(root);
  list->capacity = n + 10;
  list->items = malloc(list->capacity * sizeof(Container *));
  if (!list->items) {
    container_list_free(list);
    cJSON_Delete(root);
    return NULL;
  }

  size_t index = 0;
  cJSON *item;
  cJSON_ArrayForEach(item, root) {
    Container *c = malloc(sizeof(Container));
    if (!c)
      continue;

    c->id =
        strdup_or_null(cJSON_GetStringValue(cJSON_GetObjectItem(item, "Id")));

    const char *name_str = NULL;
    cJSON *names = cJSON_GetObjectItem(item, "Names");
    if (names && cJSON_IsArray(names)) {
      cJSON *first = cJSON_GetArrayItem(names, 0);
      name_str = cJSON_GetStringValue(first);
      if (name_str && name_str[0] == '/')
        name_str++;
    }

    fprintf(stderr, "Names: %s", name_str);

    c->name = strdup_or_null(name_str);
    c->image = strdup_or_null(
        cJSON_GetStringValue(cJSON_GetObjectItem(item, "Image")));
    c->state = strdup_or_null(
        cJSON_GetStringValue(cJSON_GetObjectItem(item, "State")));
    c->status = strdup_or_null(
        cJSON_GetStringValue(cJSON_GetObjectItem(item, "Status")));

    list->items[index++] = c;
  }
  list->count = index;
  cJSON_Delete(root);
  return list;
}
