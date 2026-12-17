# Compila como C++11 y activa avisos para detectar posibles errores.
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic

# Construye todos los programas de prueba.
all: bin/testTableEntry bin/testHashTable bin/testBSTree bin/testBSTreeDict

# Genera el ejecutable que prueba TableEntry.
bin/testTableEntry: testTableEntry.cpp TableEntry.h
	mkdir -p bin
	g++ $(CXXFLAGS) testTableEntry.cpp -o bin/testTableEntry

# Genera el ejecutable que prueba HashTable.
bin/testHashTable: testHashTable.cpp HashTable.h Dict.h TableEntry.h ../practica\ 1/ListLinked.h ../practica\ 1/List.h ../practica\ 1/Node.h
	mkdir -p bin
	g++ $(CXXFLAGS) testHashTable.cpp -o bin/testHashTable

# Genera el ejecutable que prueba BSTree.
bin/testBSTree: testBSTree.cpp BSTree.h BSNode.h
	mkdir -p bin
	g++ $(CXXFLAGS) testBSTree.cpp -o bin/testBSTree

# Genera el ejecutable que prueba BSTreeDict.
bin/testBSTreeDict: testBSTreeDict.cpp BSTreeDict.h BSTree.h BSNode.h Dict.h TableEntry.h
	mkdir -p bin
	g++ $(CXXFLAGS) testBSTreeDict.cpp -o bin/testBSTreeDict

# Construye lo necesario y ejecuta todos los ejemplos de la guia.
test: all
	./bin/testTableEntry
	./bin/testHashTable
	./bin/testBSTree
	./bin/testBSTreeDict

# Elimina los archivos generados, conservando el codigo fuente.
clean:
	rm -f *.o *.gch *.pch
	rm -rf bin

# Estos objetivos son acciones, no nombres de archivos.
.PHONY: all test clean
