CXX ?= g++
CXXFLAGS ?= -Wall -Wextra -O2 -std=c++17
TARGET = lp-map-routing

.PHONY: all test clean

all: $(TARGET)

$(TARGET): main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o $@

test: $(TARGET)
	bash tests/run.sh

clean:
	rm -f $(TARGET)
