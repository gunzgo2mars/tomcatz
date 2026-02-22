#include "docker_client.h"
#include "logger.h"
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define API_VERSION "/v1.51"

struct DockerClient {
  char socket_path[512];
};

static const char *detect_socket(void) {
  const char *env = getenv("DOCKER_HOST");
  if (env && strstr(env, "unix://")) {
    return env + 7; // skip "unix://"
  }

  if (access("/var/run/docker.sock", F_OK) == 0)
    return "/var/run/docker.sock";

  static char colima[256];
  snprintf(colima, sizeof(colima), "%s/.colima/default/docker.sock",
           getenv("HOME"));
  if (access(colima, F_OK) == 0)
    return colima;

  return NULL;
}

DockerClient *docker_client_new(void) {
  DockerClient *c = malloc(sizeof(DockerClient));
  if (!c)
    return NULL;

  strncpy(c->socket_path, detect_socket(), sizeof(c->socket_path) - 1);
  c->socket_path[sizeof(c->socket_path) - 1] = '\0';

  fprintf(stderr, "socket path: %s", detect_socket());
  fprintf(stderr, "after convert: %s", c->socket_path);
  if (access(c->socket_path, F_OK) != 0) {
    fprintf(stderr, "Cannot access socket path: %s", c->socket_path);
    free(c);
    return NULL;
  }
  return c;
}

void docker_client_free(DockerClient *client) { free(client); }

typedef struct {
  char *data;
  size_t size;
} Memory;

static size_t write_cb(void *ptr, size_t size, size_t nmemb, void *user) {
  size_t realsize = size * nmemb;
  Memory *mem = (Memory *)user;
  char *p = realloc(mem->data, mem->size + realsize + 1);
  if (!p)
    return 0;
  mem->data = p;
  memcpy(&(mem->data[mem->size]), ptr, realsize);
  mem->size += realsize;
  mem->data[mem->size] = 0;
  return realsize;
}

char *docker_client_get(DockerClient *client, const char *endpoint) {

  log_debug("GET %s \n", endpoint);
  log_debug("Using socket: %s \n", client->socket_path);
  if (!client)
    return NULL;
  CURL *curl = curl_easy_init();
  if (!curl)
    return NULL;

  char url[256];
  snprintf(url, sizeof(url), "http://localhost%s%s", API_VERSION, endpoint);

  Memory mem = {malloc(1), 0};
  mem.data[0] = 0;

  log_debug("URL: %s", url);
  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_UNIX_SOCKET_PATH, client->socket_path);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &mem);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

  CURLcode response = curl_easy_perform(curl);
  curl_easy_cleanup(curl);

  if (response != CURLE_OK) {
    log_debug("curl failed: %s \n", curl_easy_strerror(response));
    free(mem.data);
    return NULL;
  }

  return mem.data;
}

// Post action with docker engine api (start/stop/restart)
bool docker_client_post_action(DockerClient *client, const char *endpoint,
                               const char *body) {

  if (!client)
    return false;
  CURL *curl = curl_easy_init();
  if (!curl)
    return false;

  char url[256];
  snprintf(url, sizeof(url), "http://localhost%s%s", API_VERSION, endpoint);

  Memory mem = {malloc(1), 0};
  mem.data[0] = 0;

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_UNIX_SOCKET_PATH, client->socket_path);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &mem);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
  curl_easy_setopt(curl, CURLOPT_POST, 1L);
  if (body && *body)
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body);

  CURLcode response = curl_easy_perform(curl);
  long http_code = 0;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
  curl_easy_cleanup(curl);
  free(mem.data);

  return (response == CURLE_OK && http_code >= 200 && http_code < 300);
}

bool docker_client_delete_action(DockerClient *client, const char *endpoint) {
  if (!client)
    return false;

  CURL *curl = curl_easy_init();
  if (!curl)
    return false;

  char url[256];
  snprintf(url, sizeof(url), "http://localhost%s%s", API_VERSION, endpoint);

  Memory mem = {malloc(1), 0};
  mem.data[0] = 0;

  curl_easy_setopt(curl, CURLOPT_URL, url);
  curl_easy_setopt(curl, CURLOPT_UNIX_SOCKET_PATH, client->socket_path);
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_cb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &mem);
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
  curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");

  CURLcode response = curl_easy_perform(curl);
  long http_code = 0;
  curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
  curl_easy_cleanup(curl);
  free(mem.data);

  return (response == CURLE_OK && http_code >= 200 && http_code < 300);
}
