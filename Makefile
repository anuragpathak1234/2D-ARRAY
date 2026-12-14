CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
SRC := campusroute
MAPS := quad market stairs

.PHONY: all test views
all: build/route

build:
	mkdir -p build

build/route: $(SRC)/main.cpp $(SRC)/planner.hpp $(SRC)/draw.hpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

build/tests: $(SRC)/test.cpp $(SRC)/planner.hpp | build
	$(CXX) $(CXXFLAGS) $< -o $@

test: build/tests build/route
	./build/tests
	@set -e; for name in $(MAPS); do \
		./build/route $(SRC)/maps/$$name.txt svg > build/$$name.svg; \
		cmp build/$$name.svg $(SRC)/views/$$name.svg; \
	done
	@echo "All SVG comparisons are current."

views: build/route
	@set -e; for name in $(MAPS); do \
		./build/route $(SRC)/maps/$$name.txt svg > $(SRC)/views/$$name.svg; \
	done
