CC = g++
SOURCES_DIR = src
SOURCES = main.cpp application.cpp inputHandler.cpp expressionParser.cpp calculator.cpp
APP = Calculator
BUILD_DIR = build

.PHONY: all build run clean

build:
	mkdir -p $(BUILD_DIR)
	$(CC) -o $(BUILD_DIR)/$(APP) $(addprefix $(SOURCES_DIR)/,$(SOURCES))

run: build
	./$(BUILD_DIR)/$(APP)

all: run

clean:
	rm -rf $(BUILD_DIR)
