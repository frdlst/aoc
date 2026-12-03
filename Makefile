CFLAGS = -O2 -Wall -Wextra
DAYS = $(patsubst src/%.c,data/%,$(wildcard src/day*.c))

all: $(DAYS)

data/%: src/%.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(DAYS)

.PHONY: all clean
