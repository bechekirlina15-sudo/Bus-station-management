# ====================================================
# BUS STATION MANAGEMENT - MAKEFILE
# ====================================================
# HOW TO UPDATE: 
# If you add a new module (for example, 'tickets.c'),
# simply add 'src/tickets.c' to the SOURCES variable below!

CC = gcc
CFLAGS = -Wall -Iinclude
TARGET = build/bus_app

# List all your implementation (.c) files here 💻
SOURCES = src/main.c src/functions1.c src/functions2.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f build/*
