CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

all: bin/testTableEntry bin/testHashTable

bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ $(CXXFLAGS) testTableEntry.cpp -o bin/testTableEntry

bin/testHashTable: testHashTable.cpp HashTable.h Dict.h TableEntry.h ../practica\ 1/ListLinked.h ../practica\ 1/List.h ../practica\ 1/Node.h
	mkdir -p bin
	g++ $(CXXFLAGS) testHashTable.cpp -o bin/testHashTable

test: all
	./bin/testTableEntry
	./bin/testHashTable

clean:
	rm -f *.o *.gch *.pch
	rm -rf bin

.PHONY: all test clean
