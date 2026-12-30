CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -O2

attoc-qbe: src/main.c
	$(CC) $(CFLAGS) -DATTO_VERSION='"0.0.0-scaffold"' -o $@ src/main.c

clean:
	rm -f attoc-qbe attoc-qbe-session session-main.o

.PHONY: clean

# Separate binary to avoid reusing the opt-in driver in default builds.
attoc-qbe-session: src/main.c $(ATTO_SESSION_OBJECT)
	test -n "$(ATTO_SESSION_OBJECT)"
	$(CC) $(CFLAGS) -DATTO_VERSION='"0.0.0-scaffold"' -DATTO_SESSION_V1 -c $< -o session-main.o
	$(CXX) session-main.o "$(ATTO_SESSION_OBJECT)" -o $@
