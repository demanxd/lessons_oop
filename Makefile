CXX = g++
CXXFLAGS = -std=c++17 -g -O0 -Wall -Wextra -Ihdr
LDFLAGS = -lX11

TARGET = game
SRCS = src/Engine.cpp src/Game.cpp
OBJS = $(patsubst src/%.cpp,build/%.o,$(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS)

build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build $(TARGET)

.PHONY: all clean
