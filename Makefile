CC = clang
CFLAGS = -Wall -Wextra -O2 -g -Ivendor -v -DDBUG
LDFLAGS = -lncurses -lcurl

SOURCES = src/main.c src/app.c src/docker_client.c src/models.c src/ui.c vendor/cJSON.c src/constants.c src/actions.c src/logger.c vendor/cJSON.c
TARGET = tomcatz

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

clean:
	rm -f $(TARGET) src/*.o

enable-log:
	touch app.log
