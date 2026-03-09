# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -g

# Target executable
TARGET = password_manager

# Source files
SRC = main.cpp PasswordEntry.cpp PasswordManager.cpp

# Object files (derived from source files)
OBJ = $(SRC:.cpp=.o)

# Default target: Build the executable
all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up generated files
clean:
	rm -f $(OBJ) $(TARGET)

# Rebuild the project from scratch
rebuild: clean all
