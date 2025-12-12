CC = gcc
CFLAGS =  -Wall -Wextra -std=c11

all: logger_demo

logger_demo: debug_log.c
	$(CC) $(CFLAGS) -o logger_demo debug_log.c

clean:
	rm -rf logger_demo
