CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
TARGET = client
SRCS = client.cpp

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(TARGET) *.o

.PHONY: clean
