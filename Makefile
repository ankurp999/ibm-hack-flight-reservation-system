# Makefile for Airline Reservation System

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -pthread
TARGET = airline_system
SOURCE = airline_reservation_system.cpp

# Default target
all: $(TARGET)

# Compile the main program
$(TARGET): $(SOURCE)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCE)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Clean compiled files
clean:
	rm -f $(TARGET) *.txt

# Install dependencies (if needed)
install:
	@echo "No additional dependencies required. C++17 and pthread are built-in."

# Help target
help:
	@echo "Available targets:"
	@echo "  all     - Compile the program"
	@echo "  run     - Compile and run the program"
	@echo "  clean   - Remove compiled files and data files"
	@echo "  help    - Show this help message"

.PHONY: all run clean install help
