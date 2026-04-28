CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Werror
INCLUDES := -Iinclude
STATIC_BUILD_DIR := build/static
SHARED_BUILD_DIR := build/shared
LIB_DIR := lib
STATIC_LIB := $(LIB_DIR)/libgraph.a
SHARED_LIB := $(LIB_DIR)/libgraph.so
SRC := src/Graph.cpp src/PathFinder.cpp
STATIC_OBJ := $(patsubst src/%.cpp,$(STATIC_BUILD_DIR)/%.o,$(SRC))
SHARED_OBJ := $(patsubst src/%.cpp,$(SHARED_BUILD_DIR)/%.o,$(SRC))

.PHONY: all static shared clean

all: static shared

static: $(STATIC_LIB)

shared: $(SHARED_LIB)

$(STATIC_LIB): $(STATIC_OBJ) | $(LIB_DIR)
	ar rcs $@ $(STATIC_OBJ)

$(SHARED_LIB): $(SHARED_OBJ) | $(LIB_DIR)
	$(CXX) -shared -o $@ $(SHARED_OBJ)

$(STATIC_BUILD_DIR)/%.o: src/%.cpp include/Graph.h include/PathFinder.h | $(STATIC_BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(SHARED_BUILD_DIR)/%.o: src/%.cpp include/Graph.h include/PathFinder.h | $(SHARED_BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -fPIC -c $< -o $@

$(STATIC_BUILD_DIR):
	mkdir -p $(STATIC_BUILD_DIR)

$(SHARED_BUILD_DIR):
	mkdir -p $(SHARED_BUILD_DIR)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

clean:
	rm -rf build lib test_static test_shared test_static.exe test_shared.exe
