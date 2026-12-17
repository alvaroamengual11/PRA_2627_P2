// Evita definir la clase mas de una vez al incluir su cabecera.
#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
// Arbol binario de busqueda: menores a la izquierda y mayores a la derecha.
class BSTree {
private:
    // Numero de elementos del arbol.
    int nelem;
    // Raiz; nullptr representa un arbol vacio.
    BSNode<T>* root;

    // Baja por el subarbol correspondiente hasta encontrar el elemento.
    BSNode<T>* search(BSNode<T>* n, T e) const {
        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }
        if (n->elem < e) {
            return search(n->right, e);
        }
        if (n->elem > e) {
            return search(n->left, e);
        }
        return n;
    }

    // Inserta recursivamente en su posicion y rechaza duplicados.
    BSNode<T>* insert(BSNode<T>* n, T e) {
        if (n == nullptr) {
            return new BSNode<T>(e);
        }
        if (n->elem == e) {
            throw std::runtime_error("Duplicated element!");
        }
        if (n->elem < e) {
            n->right = insert(n->right, e);
        } else {
            n->left = insert(n->left, e);
        }
        return n;
    }

    // Recorre izquierda, nodo y derecha para imprimir los elementos ordenados.
    void print_inorder(std::ostream &out, BSNode<T>* n) const {
        if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem << " ";
            print_inorder(out, n->right);
        }
    }

    // Busca recursivamente el mayor elemento siguiendo los hijos derechos.
    T max(BSNode<T>* n) const {
        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }
        if (n->right != nullptr) {
            return max(n->right);
        }
        return n->elem;
    }

    // Elimina el mayor nodo del subarbol y conserva su posible hijo izquierdo.
    BSNode<T>* remove_max(BSNode<T>* n) {
        if (n->right == nullptr) {
            BSNode<T>* left = n->left;
            delete n;
            return left;
        }
        n->right = remove_max(n->right);
        return n;
    }

    // Borra recursivamente; con dos hijos usa el mayor del subarbol izquierdo.
    BSNode<T>* remove(BSNode<T>* n, T e) {
        if (n == nullptr) {
            throw std::runtime_error("Element not found!");
        }
        if (n->elem < e) {
            n->right = remove(n->right, e);
        } else if (n->elem > e) {
            n->left = remove(n->left, e);
        } else if (n->left != nullptr && n->right != nullptr) {
            // Sustituye el dato y elimina el nodo que lo contenia en el subarbol izquierdo.
            n->elem = max(n->left);
            n->left = remove_max(n->left);
        } else {
            BSNode<T>* child = n->left != nullptr ? n->left : n->right;
            delete n;
            return child;
        }
        return n;
    }

    // Libera primero ambos subarboles y despues el nodo actual.
    void delete_cascade(BSNode<T>* n) {
        if (n != nullptr) {
            delete_cascade(n->left);
            delete_cascade(n->right);
            delete n;
        }
    }

public:
    // Crea un arbol vacio, sin raiz ni elementos.
    BSTree() : nelem(0), root(nullptr) {}

    // Libera todos los nodos mediante un recorrido recursivo.
    ~BSTree() {
        delete_cascade(root);
    }

    // Devuelve el numero de elementos almacenados.
    int size() const {
        return nelem;
    }

    // Busca desde la raiz y devuelve el elemento encontrado.
    T search(T e) const {
        return search(root, e)->elem;
    }

    // Consulta el elemento usando search.
    T operator[](T e) const {
        return search(e);
    }

    // Actualiza la raiz y aumenta el contador tras insertar correctamente.
    void insert(T e) {
        root = insert(root, e);
        // El contador solo cambia si la insercion anterior no ha lanzado un error.
        nelem++;
    }

    // Actualiza la raiz y disminuye el contador tras borrar correctamente.
    void remove(T e) {
        root = remove(root, e);
        // Una eliminacion fallida conserva el numero de elementos.
        nelem--;
    }

    // Permite mostrar el objeto con cout usando el operador <<.
    friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }
};

#endif
