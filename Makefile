CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -g

smash: $(wildcard src/*.cpp src/*.h)
	$(CXX) $(CXXFLAGS) -o $@ src/*.cpp

test: smash
	./smash < examples/demo.in 2>&1 | diff - examples/demo.out && echo "demo passed"

clean:
	rm -f smash

.PHONY: test clean
