CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -I. -Ialgorithms
DEPFLAGS := -MMD -MP

TARGET    := lab6
BUILD_DIR := build

SRCS := main.cpp \
        common.cpp \
        algorithms/fcfs.cpp \
        algorithms/rr.cpp \
        algorithms/spn.cpp \
        algorithms/srt.cpp \
        algorithms/hrrn.cpp \
        algorithms/fb1.cpp \
        algorithms/fb2i.cpp \
        algorithms/aging.cpp

OBJS := $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

.PHONY: all clean rebuild test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

-include $(DEPS)

test: $(TARGET)
	@passed=0; failed=0; \
	for infile in testcases/*-input.txt; do \
		outfile=$${infile%-input.txt}-output.txt; \
		name=$$(basename "$$infile" -input.txt); \
		if ./$(TARGET) < "$$infile" | diff --strip-trailing-cr -u "$$outfile" - > /dev/null; then \
			echo "[PASS] $$name"; \
			passed=$$((passed + 1)); \
		else \
			echo "[FAIL] $$name"; \
			./$(TARGET) < "$$infile" | diff --strip-trailing-cr -u "$$outfile" -; \
			failed=$$((failed + 1)); \
		fi; \
	done; \
	echo "------------------------------"; \
	echo "Passed: $$passed | Failed: $$failed"; \
	[ $$failed -eq 0 ]

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

rebuild: clean all