#include "app.h"
#include <stdio.h>

int main(void) {
  App *app = app_new();
  if (!app) {
    fprintf(stderr, "Failed to initialize. Is Docker running ? \n");
    return 1;
  }

  app_run(app);
  app_free(app);
  return 0;
}
