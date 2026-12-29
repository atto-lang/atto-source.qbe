CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

attoc-qbe: src/main.c
	$(CC) $(CFLAGS) -DATTO_VERSION='"0.0.0-scaffold"' -o $@ src/main.c

clean:
	rm -f attoc-qbe

.PHONY: clean
