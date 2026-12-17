// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
// Entrada del diccionario: una clave y su valor asociado.
class TableEntry {
public:
    // Clave usada para buscar y comparar entradas.
    std::string key;
    // Valor asociado a la clave.
    V value;

    // Crea una entrada; los campos que no se reciben se inicializan por defecto.
    TableEntry() : key(""), value() {}
    // Crea una entrada; los campos que no se reciben se inicializan por defecto.
    TableEntry(std::string key) : key(key), value() {}
    // Crea una entrada; los campos que no se reciben se inicializan por defecto.
    TableEntry(std::string key, V value) : key(key), value(value) {}

    // Compara las claves.
    friend bool operator==(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key == b.key;
    }

    // Comprueba si las claves son distintas.
    friend bool operator!=(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key != b.key;
    }

    // Ordena las entradas por clave, sin comparar sus valores.
    friend bool operator<(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key < b.key;
    }

    // Ordena las entradas por clave, sin comparar sus valores.
    friend bool operator>(const TableEntry<V>& a, const TableEntry<V>& b) {
        return a.key > b.key;
    }

    // Permite mostrar el objeto con cout usando el operador <<.
    friend std::ostream& operator<<(std::ostream& out, const TableEntry<V>& e) {
        return out << "('" << e.key << "' => " << e.value << ")";
    }
};

#endif
