# Define variables
CXX = g++
CXXFLAGS = -I$(SYSTEMC_HOME)/include -DSC_ALLOW_DEPRECATED_IEEE_API
LDFLAGS = -L$(SYSTEMC_HOME)/lib-linux64 -lsystemc
SOURCES = src/main.c src/program.cpp
TARGET = src/main

# Default target
all: $(TARGET)

# Link target
$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) $(LDFLAGS) -o $(TARGET)

# Clean up
clean:
	rm -f $(TARGET)

.PHONY: all clean
