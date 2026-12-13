CXX = g++
CXXFLAGS = -std=c++17 -O2 $(addprefix -I,$(shell find src -type d))
SRCS = $(shell find src -name "*.cpp")
OBJS = $(SRCS:src/%.cpp=build/%.o)
TARGET = game

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf build $(TARGET)

.PHONY: all clean
