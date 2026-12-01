CC ?= gcc
CFLAGS ?= -O2 -std=c11 -Wall -Wextra

all: ribbon

ribbon: src/ribbon.c
	$(CC) $(CFLAGS) $< -o $@ -lm

test: ribbon
	./ribbon

clean:
	rm -f ribbon
