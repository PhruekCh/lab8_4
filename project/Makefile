CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2

# Final program
program: main.o math_utils.o
	$(CC) $(CFLAGS) -o program main.o math_utils.o

# Unit test for the module only
test_math: test_math.o math_utils.o
	$(CC) $(CFLAGS) -o test_math test_math.o math_utils.o

# How to turn .c into .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Shortcuts
all: program test_math

clean:
	rm -f *.o program test_math test_math.exe program.exe

.PHONY: all clean
