CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11 -g -Iinclude
TARGET  = build/bus_app
SOURCES = $(wildcard src/*.c)

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard include/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# run from the project root, the data files use relative paths (files/info/...)
run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build

.PHONY: all run clean
