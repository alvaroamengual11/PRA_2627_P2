CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

all: bin/testTableEntry

bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ $(CXXFLAGS) testTableEntry.cpp -o bin/testTableEntry

test: all
	./bin/testTableEntry

clean:
	rm -f *.o *.gch *.pch
	rm -rf bin

.PHONY: all test clean
