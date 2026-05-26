CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
TARGET = atm
SRCS = main.cpp atm.cpp data.cpp

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET)
