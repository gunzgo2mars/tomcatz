#include "constants.h"

// Status Message
const char *STATUS_OK = "OK";
const char *STATUS_ERR = "ERR";

// UI Message
const char *HEADER_TITLE = "q = quit | r = refresh | ↑↓/jk = navigate up/down";
const char *FOOTER_HELP = "↑↓/jk = select | r = refresh | q = quit";
const char *NO_CONTAINERS_MESSAGE = "No container found or Docker not response";
const char *DOCKER_NOT_FOUND_MESSAGE =
    "Docker socket not found. Try running docker again.";
const char *ERROR_JSON_MESSAGE = "Invalid JSON response from docker engine API";

// Action UI Message
const char *FOOTER_ACTIONS = " s = Start | t = Stop | R = Restart | d = Remove "
                             "| Enter = Inspect | r = Refresh | q = Quit";
const char *CONFIRM_DELETE_TITLE = " Confirm delete";
const char *CONFIRM_DELETE_QUESTION = " Really delete container \"%s\"? (y/n)";
const char *INSPECT_TITLE = " Container Inspect (q = close) ";
const char *NO_CONTAINER_SELECTED = "No container selected";
