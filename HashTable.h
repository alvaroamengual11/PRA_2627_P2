// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../practica 1/ListLinked.h"

template <typename V>
// Diccionario con cubetas y listas enlazadas para resolver colisiones.
class HashTable : public Dict<V> {
private:
    // Numero de entradas almacenadas.
    int n;
    // Numero de cubetas de la tabla.
    int max;
    // Array de listas: cada lista resuelve las colisiones de una cubeta.
    ListLinked<TableEntry<V>>* table;

    // Suma los codigos de los caracteres y calcula la cubeta con el modulo.
    int h(std::string key) {
        unsigned long long suma = 0;
        for (unsigned char c : key) suma += c;
        return suma % max;
    }

public:
    // Comprueba la capacidad y reserva un array de listas vacias.
    HashTable(int size) : n(0), max(size) {
        if (size <= 0) throw std::invalid_argument("Capacity must be positive!");
        table = new ListLinked<TableEntry<V>>[size];
    }

    // Libera las cubetas y sus listas enlazadas.
    ~HashTable() override { delete[] table; }

    // Rechaza claves repetidas e inserta la entrada en su cubeta.
    void insert(std::string key, V value) override {
        int i = h(key);
        TableEntry<V> e(key, value);
        if (table[i].search(e) != -1)
            throw std::runtime_error("Key '" + key + "' already exists!");
        table[i].prepend(e);
        n++;
    }

    // Busca la clave y devuelve su valor; si no existe, lanza un error.
    V search(std::string key) override {
        int i = h(key);
        int pos = table[i].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        return table[i].get(pos).value;
    }

    // Elimina una clave existente y devuelve el valor que tenia.
    V remove(std::string key) override {
        int i = h(key);
        int pos = table[i].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        V value = table[i].remove(pos).value;
        n--;
        return value;
    }

    // Devuelve el numero de pares clave y valor del diccionario.
    int entries() override { return n; }
    // Devuelve el numero de cubetas disponibles.
    int capacity() { return max; }
    // Consulta por clave usando search.
    V operator[](std::string key) { return search(key); }

    // Permite mostrar el objeto con cout usando el operador <<.
    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max
            << "]\n==============\n\n";
        for (int i = 0; i < th.max; i++)
            out << "== Cubeta " << i << " ==\n\n" << th.table[i] << "\n\n";
        return out << "==============\n";
    }
};

#endif
