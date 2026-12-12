CXX := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra

SRCS := main.cpp lexer.cpp parser.cpp codegen.cpp
TARGET := neon

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRCS) *.h
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET) *_neon_out *_neon.cpp
