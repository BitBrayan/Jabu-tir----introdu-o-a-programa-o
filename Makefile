CXX := g++
CXXFLAGS := -Wall -Wextra -g3
LDFLAGS := -lsfml-graphics -lsfml-window -lsfml-system
SRC := main.cpp Player.cpp Floor.cpp
TARGET := output/main

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET) $(LDFLAGS)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
