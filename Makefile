CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc
CORE = src/TicketQueue.cpp src/ActionStack.cpp src/HelpDesk.cpp src/Simulation.cpp
HEADERS = $(wildcard src/*.h)

helpdesk: $(CORE) src/main.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE) src/main.cpp -o helpdesk

test_m1: $(CORE) tests/test_m1.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE) tests/test_m1.cpp -o test_m1

test_m2: $(CORE) tests/test_m2.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE) tests/test_m2.cpp -o test_m2

test_m3: $(CORE) tests/test_m3.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE) tests/test_m3.cpp -o test_m3

test_m4: $(CORE) tests/test_m4.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(CORE) tests/test_m4.cpp -o test_m4

test: test_m1 test_m2 test_m3 test_m4
	./test_m1
	./test_m2
	./test_m3
	./test_m4

clean:
	rm -f helpdesk test_m1 test_m2 test_m3 test_m4

.PHONY: test clean