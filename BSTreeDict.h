// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <string>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
// Adapta las operaciones del arbol a un diccionario de claves y valores.
class BSTreeDict : public Dict<V> {
private:
    // Arbol que ordena las entradas por su clave.
    BSTree<TableEntry<V>>* tree;

public:
    // Crea el arbol que guardara los pares clave y valor.
    BSTreeDict() : tree(new BSTree<TableEntry<V>>) {}

    // Borra el arbol que almacena las entradas.
    ~BSTreeDict() {
        delete tree;
    }

    // Devuelve el numero de pares clave y valor del diccionario.
    int entries() override {
        return tree->size();
    }

    // Convierte el par clave y valor en una entrada y lo inserta en el arbol.
    void insert(std::string key, V value) override {
        tree->insert(TableEntry<V>(key, value));
    }

    // Busca una entrada por clave y devuelve su valor.
    V search(std::string key) override {
        return tree->search(TableEntry<V>(key)).value;
    }

    // Guarda el valor, elimina la entrada del arbol y devuelve el valor guardado.
    V remove(std::string key) override {
        TableEntry<V> entry(key);
        V value = tree->search(entry).value;
        tree->remove(entry);
        return value;
    }

    // Consulta por clave usando search.
    V operator[](std::string key) {
        return search(key);
    }

    // Permite mostrar el objeto con cout usando el operador <<.
    friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs) {
        return out << *bs.tree;
    }
};

#endif
