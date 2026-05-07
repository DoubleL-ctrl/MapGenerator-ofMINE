# MapGenerator - Fantasy World Map Generator
# Pure C, no external engines

CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c11 -O2
LDFLAGS = -lm -lSDL2 -lSDL2_ttf -lcairo -lsqlite3 -ljansson
# Optional (uncomment if installed): -lGL -lEGL -lxml2

# Directories
SRC = src
INC = include
BIN = bin

# Modules
MODULES = core world db generation names lorebook timeline render export ui

# Sources
SRCS = $(wildcard $(SRC)/main.c) $(foreach mod,$(MODULES),$(wildcard $(SRC)/$(mod)/*.c))
OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

# Main target
TARGET = $(BIN)/mapgenerator

.PHONY: all clean deps dirs

all: dirs $(TARGET)

dirs:
	mkdir -p $(BIN)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Include dependencies
-include $(DEPS)

# Pattern rules
$(SRC)/%.o: $(SRC)/%.c
	$(CC) $(CFLAGS) -MMD -c -o $@ $< -I$(INC)

# Dependencies
deps:
	@echo "Installing dependencies on Fedora..."
	@sudo dnf install gcc SDL2-devel cairo-devel mesa-libGL-devel sqlite-devel libxml2-devel jansson-devel

clean:
	rm -rf $(BIN) $(OBJS) $(DEPS)

re: clean all

.PHONY: test
test: $(TARGET)
	./$(TARGET) --version
