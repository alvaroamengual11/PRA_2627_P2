#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../practica 1/ListLinked.h"

template <typename V>
class HashTable : public Dict<V> {
private:
    int n;
    int max;
    ListLinked<TableEntry<V>>* table;

    int h(std::string key) {
        unsigned long long suma = 0;
        for (unsigned char c : key) suma += c;
        return suma % max;
    }

public:
    HashTable(int size) : n(0), max(size) {
        if (size <= 0) throw std::invalid_argument("Capacity must be positive!");
        table = new ListLinked<TableEntry<V>>[size];
    }

    ~HashTable() override { delete[] table; }

    void insert(std::string key, V value) override {
        int i = h(key);
        TableEntry<V> e(key, value);
        if (table[i].search(e) != -1)
            throw std::runtime_error("Key '" + key + "' already exists!");
        table[i].prepend(e);
        n++;
    }

    V search(std::string key) override {
        int i = h(key);
        int pos = table[i].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        return table[i].get(pos).value;
    }

    V remove(std::string key) override {
        int i = h(key);
        int pos = table[i].search(TableEntry<V>(key));
        if (pos == -1) throw std::runtime_error("Key '" + key + "' not found!");
        V value = table[i].remove(pos).value;
        n--;
        return value;
    }

    int entries() override { return n; }
    int capacity() { return max; }
    V operator[](std::string key) { return search(key); }

    friend std::ostream& operator<<(std::ostream& out, const HashTable<V>& th) {
        out << "HashTable [entries: " << th.n << ", capacity: " << th.max
            << "]\n==============\n\n";
        for (int i = 0; i < th.max; i++)
            out << "== Cubeta " << i << " ==\n\n" << th.table[i] << "\n\n";
        return out << "==============\n";
    }
};

#endif
