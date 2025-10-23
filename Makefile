# Makefile

CC       := gcc
CFLAGS   := -std=c17 -Wall -Wextra -pedantic -g
CPPFLAGS := -I.

SRC := shape.c circle.c rectangle.c mi.c
OBJ := $(SRC:.c=.o)

# Default target
all: mi

mi: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

# Generic compile rule (rebuild when headers change)
operable.h measurable.h shape.h circle.h rectangle.h:

%.o: %.c operable.h measurable.h shape.h circle.h rectangle.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: mi
	./mi

clean:
	rm -f $(OBJ) mi

.PHONY: all run clean
