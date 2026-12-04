#include <iostream>
#include <utility> // Para std::move
#include "nodoSimple.cpp";

/**
 * @brief Clase que representa una lista simplemente enlazada de enteros.
 */
class Lista {
private:
    Nodo* cabeza_; /**< Puntero al primer nodo de la lista. */
    int n_;        /**< Número de elementos almacenados en la lista. */

public:
    /**
     * @brief Constructor por defecto. Crea una lista vacía.
     */
    Lista() {
        cabeza_ = nullptr;
        n_ = 0;
    }

    /**
     * @brief Destructor de la lista. Libera la memoria de todos los nodos.
     */
    ~Lista() {
        while (cabeza_ != nullptr) {
            Nodo* borra = cabeza_;
            cabeza_ = borra->getSiguiente();
            delete borra;
        }
    }

    /**
     * @brief Constructor de copia (Deep copy).
     * @param origin Lista fuente desde la cual se copian los elementos.
     */
    Lista(const Lista& origin) {
        cabeza_ = nullptr;
        n_ = 0;
        Nodo* aux = origin.cabeza_;
        while (aux != nullptr) {
            insertarElemento(aux->getDato());
            aux = aux->getSiguiente();
        }
        invertirLista();
    }

    /**
     * @brief Operador de asignación por copia sin std::swap.
     * @param origin Lista fuente de la cual se asignarán los elementos.
     * @return Referencia a la lista actual (*this).
     */
    Lista& operator=(const Lista& origin) {
        // 1. Control de autoasignación (evita destruir el propio objeto si es l1 = l1)
        if (this != &origin) {
            // 2. Liberar la memoria actual de la lista
            while (cabeza_ != nullptr) {
                Nodo* borra = cabeza_;
                cabeza_ = borra->getSiguiente();
                delete borra;
            }
            n_ = 0;

            // 3. Copiar los elementos del origen uno a uno
            Nodo* aux = origin.cabeza_;
            while (aux != nullptr) {
                insertarElemento(aux->getDato());
                aux = aux->getSiguiente();
            }
            invertirLista();
        }
        return *this;
    }

    /**
     * @brief Constructor de movimiento (Move constructor).
     * @param origin Lista temporal (rvalue) cuyos recursos serán extraídos.
     */
    Lista(Lista&& origin) noexcept {
        cabeza_ = origin.cabeza_;
        n_ = origin.n_;
        origin.cabeza_ = nullptr;
        origin.n_ = 0;
    }

    /**
     * @brief Operador de asignación por movimiento (Move assignment) sin std::swap.
     * @param origin Lista temporal (rvalue) cuyos recursos serán movidos.
     * @return Referencia a la lista actual (*this).
     */
    Lista& operator=(Lista&& origin) noexcept {
        // 1. Control de autoasignación
        if (this != &origin) {
            // 2. Liberar la memoria actual de la lista
            while (cabeza_ != nullptr) {
                Nodo* borra = cabeza_;
                cabeza_ = borra->getSiguiente();
                delete borra;
            }

            // 3. Robar los punteros y el tamaño de la lista origen
            cabeza_ = origin.cabeza_;
            n_ = origin.n_;

            // 4. Dejar el objeto origen en estado vacuo
            origin.cabeza_ = nullptr;
            origin.n_ = 0;
        }
        return *this;
    }

    /**
     * @brief Obtiene la cantidad total de elementos en la lista.
     * @return Número de nodos.
     */
    int getTamano() const {
        return n_;
    }

    /**
     * @brief Obtiene el puntero a la cabeza de la lista.
     * @return Puntero al primer nodo.
     */
    Nodo* getCabeza() const {
        return cabeza_;
    }

    /**
     * @brief Inserta un nuevo elemento al inicio de la lista.
     * @param valor Valor entero a insertar.
     */
    void insertarElemento(int valor) {
        Nodo* nodo = new Nodo(valor, nullptr);
        n_ += 1;
        nodo->setSiguiente(cabeza_);
        cabeza_ = nodo;
    }

    /**
     * @brief Inserta un nuevo elemento en la posición indicada.
     * @param valor Valor entero a insertar.
     * @param indice Posición basada en cero donde se insertará el elemento.
     */
    void insertarElementoEnPosicion(int valor, int indice) {
        if (indice < 0 || indice > n_) return;

        if (indice == 0) {
            insertarElemento(valor);
            return;
        }

        Nodo* anterior = cabeza_;
        int i = 0;
        while (i < indice - 1) {
            anterior = anterior->getSiguiente();
            i++;
        }

        Nodo* nodo = new Nodo(valor, anterior->getSiguiente());
        anterior->setSiguiente(nodo);
        n_ += 1;
    }

    /**
     * @brief Imprime todos los elementos de la lista por pantalla.
     */
    void imprimirLista() const {
        Nodo* siguiente = cabeza_;
        for (int i = 0; i < n_; i++) {
            std::cout << siguiente->getDato() << " ";
            siguiente = siguiente->getSiguiente();
        }
        std::cout << std::endl;
    }

    /**
     * @brief Elimina un nodo en la posición dada.
     * @param indice Posición basada en cero del nodo a eliminar.
     */
    void eliminarNodo(int indice) {
        if (indice < 0 || indice >= n_) return;

        if (indice == 0) {
            Nodo* eliminar = cabeza_;
            cabeza_ = eliminar->getSiguiente();
            delete eliminar;
            n_--;
            return;
        }

        Nodo* eliminanodo_anterio = cabeza_;
        for (int i = 0; i < indice - 1; i++) {
            eliminanodo_anterio = eliminanodo_anterio->getSiguiente();
        }

        Nodo* eliminanodo = eliminanodo_anterio->getSiguiente();
        eliminanodo_anterio->setSiguiente(eliminanodo->getSiguiente());
        delete eliminanodo;
        n_--;
    }

    /**
     * @brief Invierte el orden de los nodos en la lista in-situ.
     */
    void invertirLista() {
        Nodo* anterior = nullptr;
        Nodo* actual = cabeza_;
        Nodo* siguiente = nullptr;

        for (int i = 0; i < n_; i++) {
            siguiente = actual->getSiguiente();
            actual->setSiguiente(anterior);
            anterior = actual;
            actual = siguiente;
        }
        cabeza_ = anterior;
    }
};
