CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: gravity

gravity: src/gravity.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: gravity
	./gravity

clean:
	rm -f gravity
