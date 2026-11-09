CC      = clang CFLAGS  = -Wall -Wextra -Werror -g -std=c11
All compiled output (.o files and the program) goes here.
This folder is listed in .gitignore, so Git never sees it.
BUILD   = build
TARGET  = $(BUILD)/bus_station SRCS    = main.c menu.c station.c list.c input.c departure.c OBJS    = $(SRCS:%.c=$(BUILD)/%.o)     # main.c -> build/main.o, etc.
---- Link: join all .o files into the program ----
$(TARGET): $(OBJS) $(CC) $(CFLAGS) -o $@ $^
---- Compile: any file.c -> build/file.o ----
"| $(BUILD)" means: make sure the build folder exists first.
$(BUILD)/%.o: %.c | $(BUILD) $(CC) $(CFLAGS) -c $< -o $@
$(BUILD): mkdir -p $(BUILD)
---- Which headers each .o depends on ----
If one of these headers changes, the .o is recompiled.
$(BUILD)/main.o:      departure.h list.h station.h menu.h $(BUILD)/menu.o:      menu.h input.h departure.h $(BUILD)/station.o:   station.h list.h input.h departure.h $(BUILD)/list.o:      list.h departure.h $(BUILD)/input.o:     input.h departure.h $(BUILD)/departure.o: departure.h
---- Shortcuts ----
run: $(TARGET) ./$(TARGET)
clean: rm -rf $(BUILD)
.PHONY: run clean

