// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef DICT_H
#define DICT_H

#include <string>

template <typename V>
// Interfaz de diccionario: relaciona claves string con valores genericos.
class Dict {
public:
    // Asocia un valor a una clave nueva; una clave repetida produce un error.
    virtual void insert(std::string key, V value) = 0;
    // Busca la clave y devuelve su valor; si no existe, lanza un error.
    virtual V search(std::string key) = 0;
    // Elimina una clave existente y devuelve el valor que tenia.
    virtual V remove(std::string key) = 0;
    // Devuelve el numero de pares clave y valor del diccionario.
    virtual int entries() = 0;
    // Permite destruir un diccionario mediante su interfaz.
    virtual ~Dict() = default;
};

#endif
