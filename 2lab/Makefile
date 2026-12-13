CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Isrc
SRC = $(wildcard src/*.cpp)
TARGET = notes

all: $(TARGET)

$(TARGET): $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
