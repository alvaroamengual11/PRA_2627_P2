// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef BSNODE_H
#define BSNODE_H

#include <ostream>

template <typename T>
// Nodo del arbol con un elemento y dos enlaces a sus hijos.
class BSNode {
public:
    // Elemento guardado en el nodo.
    T elem;
    // Raiz del subarbol de elementos menores.
    BSNode<T>* left;
    // Raiz del subarbol de elementos mayores.
    BSNode<T>* right;

    // Guarda el elemento y los enlaces a sus dos hijos.
    BSNode(T elem, BSNode<T>* left = nullptr, BSNode<T>* right = nullptr)
        : elem(elem), left(left), right(right) {}

    // Permite mostrar el objeto con cout usando el operador <<.
    friend std::ostream& operator<<(std::ostream &out, const BSNode<T> &bsn) {
        return out << bsn.elem;
    }
};

#endif
