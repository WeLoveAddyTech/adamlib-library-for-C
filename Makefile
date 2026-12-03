
CC = gcc
AR = ar

CFLAGS = -Wall -Wextra -Iinclude

SRC = src/adamlib.c
OBJ = build/adamlib.o
LIB = build/libadamlib.a

all: $(LIB)

$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)

$(LIB): $(OBJ)
	$(AR) rcs $(LIB) $(OBJ)

example: $(LIB)
	$(CC) $(CFLAGS) examples/main.c -Lbuild -ladamlib -o build/example.exe

test: $(LIB)
	$(CC) $(CFLAGS) tests/test_input.c -Lbuild -ladamlib -o build/test_input.exe

clean:
	rm -f build/*.o build/*.a build/*.exe

.PHONY: all example test clean
