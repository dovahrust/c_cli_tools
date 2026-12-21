CC             ?= cc
EXEC_EXTENSION ?= out
CFLAGS         ?= -Wall -Wextra -O2 -std=c11

BINS  := bins
TOOLS := $(patsubst %/,%,$(dir $(wildcard */main.c)))

.PHONY: all clean $(TOOLS)

all: $(TOOLS)

$(TOOLS): %: $(BINS)/%.$(EXEC_EXTENSION)

$(BINS)/%.$(EXEC_EXTENSION): %/main.c | $(BINS)
	$(CC) $(CFLAGS) -o $@ $<

$(BINS):
	mkdir -p $(BINS)

clean:
	rm -rf $(BINS)