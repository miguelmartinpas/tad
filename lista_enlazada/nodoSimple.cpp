#include <iostream>
#include <utility> // Para std::move

/**
 * @brief Clase que representa un nodo de una lista simplemente enlazada.
 */
class Nodo {
private:
    int dato_;           /**< Valor numérico almacenado en el nodo. */
    Nodo* siguiente_;    /**< Puntero al siguiente nodo de la lista. */

public:
    /**
     * @brief Constructor con parámetros para la clase Nodo.
     * @param dato Valor entero a almacenar.
     * @param siguiente Puntero al siguiente nodo (por defecto nullptr).
     */
    Nodo(int dato, Nodo* siguiente = nullptr) {
        dato_ = dato;
        siguiente_ = siguiente;
    }

    /**
     * @brief Obtiene el dato almacenado en el nodo.
     * @return Valor entero del nodo.
     */
    int getDato() const {
        return dato_;
    }

    /**
     * @brief Obtiene una referencia al dato almacenado en el nodo.
     * @return Referencia al valor entero del nodo.
     */
    int& getDatoRef() {
        return dato_;
    }

    /**
     * @brief Obtiene una referencia constante al dato almacenado en el nodo.
     * @return Referencia constante al valor entero del nodo.
     */
    const int& getDatoRef() const {
        return dato_;
    }

    /**
     * @brief Modifica el dato almacenado en el nodo.
     * @param dato Nuevo valor entero.
     */
    void setDato(int dato) {
        dato_ = dato;
    }

    /**
     * @brief Obtiene el puntero al siguiente nodo.
     * @return Puntero al siguiente nodo.
     */
    Nodo* getSiguiente() const {
        return siguiente_;
    }

    /**
     * @brief Modifica la referencia al siguiente nodo.
     * @param siguiente Puntero al nuevo nodo siguiente.
     */
    void setSiguiente(Nodo* siguiente) {
        siguiente_ = siguiente;
    }
};
