CC ?= cc
EXEC_EXTENSION ?= out
CFLAGS ?= -Wall -Wextra -O2 -std=c11
make_cp: cp/main.c
	$(CC) $(CFLAGS) -o cp.$(EXEC_EXTENSION) $<
clean_cp:
	rm -f cp.$(EXEC_EXTENSION)