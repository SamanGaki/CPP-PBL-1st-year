# Linux / macOS / MSYS2:  make && make run
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2 -Iinclude
SRC      := $(shell find src -name '*.cpp')
ifeq ($(OS),Windows_NT)
  EXE := build/ashen_hours.exe
  LIBS := -lws2_32
else
  EXE := build/ashen_hours
  LIBS := -pthread
endif
all: $(EXE)
$(EXE): $(SRC)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $(SRC) -o $(EXE) $(LIBS)
run: $(EXE)
	./$(EXE)
clean:
	rm -rf build
.PHONY: all run clean
