# Makefile for CPU Simulator Project

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -g
TARGET = cpu_simulator

# Source files
SRC_DIR = src
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/instruction.cpp \
          $(SRC_DIR)/memory/memory.cpp \
          $(SRC_DIR)/memory/cache.cpp \
          $(SRC_DIR)/predictor/branch_predictor.cpp \
          $(SRC_DIR)/simulator/cpu_simulator.cpp

# Object files
OBJ_DIR = build
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SOURCES))

# Create necessary directories
$(shell mkdir -p $(OBJ_DIR) $(OBJ_DIR)/memory $(OBJ_DIR)/predictor $(OBJ_DIR)/simulator)

# Main target
all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo "Build complete! Run with: ./$(TARGET)"

# Compile source files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean build files
clean:
	rm -rf $(OBJ_DIR) $(TARGET)
	@echo "Clean complete!"

# Run the simulator
run: $(TARGET)
	./$(TARGET)

# Debug build
debug: CXXFLAGS += -DDEBUG -O0
debug: clean $(TARGET)

# Help
help:
	@echo "CPU Simulator Makefile"
	@echo ""
	@echo "Targets:"
	@echo "  all      - Build the simulator (default)"
	@echo "  clean    - Remove build files"
	@echo "  run      - Build and run the simulator"
	@echo "  debug    - Build with debug symbols"
	@echo "  help     - Show this help message"

.PHONY: all clean run debug help
