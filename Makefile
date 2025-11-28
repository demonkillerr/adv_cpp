CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
TARGETS = pointers smart_pointers std_move auto
SRCS = pointers.cpp smart_pointers.cpp std_move.cpp auto.cpp

# Default target - build all
all: $(TARGETS)

# Compile pointers
pointers: pointers.cpp
	$(CXX) -std=c++14 -Wall -Wextra -O2 pointers.cpp -o pointers

# Compile smart_pointers
smart_pointers: smart_pointers.cpp
	$(CXX) -std=c++14 -Wall -Wextra -O2 smart_pointers.cpp -o smart_pointers

# Compile std_move
std_move: std_move.cpp
	$(CXX) -std=c++14 -Wall -Wextra -O2 std_move.cpp -o std_move

# Compile auto (needs C++17 for structured bindings)
auto: auto.cpp
	$(CXX) $(CXXFLAGS) -O2 auto.cpp -o auto

# Debug builds
debug-pointers: pointers.cpp
	$(CXX) -std=c++14 -Wall -Wextra -g -O0 pointers.cpp -o pointers

debug-smart: smart_pointers.cpp
	$(CXX) -std=c++14 -Wall -Wextra -g -O0 smart_pointers.cpp -o smart_pointers

debug-move: std_move.cpp
	$(CXX) -std=c++14 -Wall -Wextra -g -O0 std_move.cpp -o std_move

debug-auto: auto.cpp
	$(CXX) $(CXXFLAGS) -g -O0 auto.cpp -o auto

debug: debug-pointers debug-smart debug-move debug-auto

# Run programs
run-pointers: pointers
	./pointers

run-smart: smart_pointers
	./smart_pointers

run-move: std_move
	./std_move

run-auto: auto
	./auto

run-all: $(TARGETS)
	@echo "Running pointers..."
	./pointers
	@echo "\n\nRunning smart_pointers..."
	./smart_pointers
	@echo "\n\nRunning std_move..."
	./std_move
	@echo "\n\nRunning auto..."
	./auto

# Clean build artifacts
clean:
	rm -f $(TARGETS)

# Phony targets
.PHONY: all debug debug-pointers debug-smart debug-move debug-auto run-pointers run-smart run-move run-auto run-all clean
