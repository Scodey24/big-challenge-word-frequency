CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -Iinclude
TARGET = program

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET) data/hasil.bin

-include $(OBJ:.o=.d)

.PHONY: all run clean