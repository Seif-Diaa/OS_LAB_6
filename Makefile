CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -I. -Ialgorithms

TARGET = lab6

SRCS = main.cpp \
       common.cpp \
       algorithms/fcfs.cpp \
       algorithms/rr.cpp \
       algorithms/spn.cpp \
       algorithms/srt.cpp \
       algorithms/hrrn.cpp \
       algorithms/fb1.cpp \
       algorithms/fb2i.cpp \
       algorithms/aging.cpp

OBJS = $(SRCS:.cpp=.o)
HEADERS = common.hpp algorithms/algorithms.hpp

# default target: build the lab6 binary in the root directory
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# compile each source file and rebuild if headers change
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARGET).exe

.PHONY: all clean