CFLAGS = -O2 -Wall -Wextra
LDLIBS = -lm
DAYS = $(patsubst src/%.c,data/%,$(wildcard src/day*.c))

all: $(DAYS)

data/%: src/%.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(DAYS)

.PHONY: all clean
