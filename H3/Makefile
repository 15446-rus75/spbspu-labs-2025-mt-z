CXX := g++

CXXFLAGS := -std=c++23 -Wall -Wextra -O2 -g

TARGET := program

SOURCES := $(wildcard *.cpp)

OBJECTS := $(SOURCES:.cpp=.o)

all: build

build: $(TARGET)

$(TARGET): $(OBJECTS)
	@$(CXX) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	@$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	@./$(TARGET) $(ARGS)

clean:
	@rm -f $(OBJECTS) $(TARGET)

.PHONY: all build run clean
