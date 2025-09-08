# Makefile for Minesweeper C++
# Usage: make build

CXX = g++
CXXFLAGS = -std=c++17 -static-libgcc -static-libstdc++
TARGET = bin/minesweeper.exe
SOURCE = minesweeper/code.cpp
SETTING_FILE = minesweeper/setting.txt

# Default target
all: build

# Create bin directory if it doesn't exist
bin:
	@if not exist bin mkdir bin

# Build the executable
build: bin
	@echo Building Minesweeper...
	$(CXX) -o $(TARGET) $(SOURCE) $(CXXFLAGS)
	@if exist $(SETTING_FILE) copy $(SETTING_FILE) bin\setting.txt >nul
	@echo Build complete! Executable: $(TARGET)

# Clean build artifacts
clean:
	@if exist bin rmdir /s /q bin
	@echo Cleaned build directory

# Run the game
run: build
	@cd bin && minesweeper.exe

.PHONY: all build clean run
