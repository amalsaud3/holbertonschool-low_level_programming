CC = gcc
CFLAGS = -Wall -Wextra -pedantic -g
PROGS = aliasing_example crash_example heap_example stack_example

all: $(PROGS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGS)
