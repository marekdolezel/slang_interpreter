CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
SRCS = src/Lexer.cpp src/Parser.cpp src/Interpreter.cpp src/SlangFunction.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = slang

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@ -Iinclude

clean:
	rm -f $(OBJS) $(TARGET)
