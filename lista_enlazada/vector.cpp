#include <utility>
#include <stdexcept>
#include "listaEnlazadaSimple.cpp"

class Vector {
private:
    Lista lista_;

    Nodo* nodoEn(int indice) const {
        Nodo* nodo = lista_.getCabeza();
        int i = 0;
        while (i < indice) {
            nodo = nodo->getSiguiente();
            i++;
        }
        return nodo;
    }

public:
    Vector() : lista_() {}

    ~Vector() {}

    Vector(const Vector& otro) : lista_(otro.lista_) {}

    Vector& operator=(const Vector& otro) {
        if (this != &otro) {
            lista_ = otro.lista_;
        }
        return *this;
    }

    Vector(Vector&& otro) noexcept : lista_(std::move(otro.lista_)) {}

    Vector& operator=(Vector&& otro) noexcept {
        if (this != &otro) {
            lista_ = std::move(otro.lista_);
        }
        return *this;
    }

    int size() const {
        return lista_.getTamano();
    }

    bool empty() const {
        return lista_.getTamano() == 0;
    }

    void clear() {
        lista_ = Lista();
    }

    int& operator[](int indice) {
        return nodoEn(indice)->getDatoRef();
    }

    const int& operator[](int indice) const {
        return nodoEn(indice)->getDatoRef();
    }

    int& at(int indice) {
        if (indice < 0 || indice >= lista_.getTamano()) {
            throw std::out_of_range("Vector::at: indice fuera de rango");
        }
        return nodoEn(indice)->getDatoRef();
    }

    const int& at(int indice) const {
        if (indice < 0 || indice >= lista_.getTamano()) {
            throw std::out_of_range("Vector::at: indice fuera de rango");
        }
        return nodoEn(indice)->getDatoRef();
    }

    int& front() {
        return nodoEn(0)->getDatoRef();
    }

    const int& front() const {
        return nodoEn(0)->getDatoRef();
    }

    int& back() {
        return nodoEn(lista_.getTamano() - 1)->getDatoRef();
    }

    const int& back() const {
        return nodoEn(lista_.getTamano() - 1)->getDatoRef();
    }

    void push_back(int valor) {
        lista_.insertarElementoEnPosicion(valor, lista_.getTamano());
    }

    void pop_back() {
        lista_.eliminarNodo(lista_.getTamano() - 1);
    }

    void insert(int indice, int valor) {
        lista_.insertarElementoEnPosicion(valor, indice);
    }

    void erase(int indice) {
        lista_.eliminarNodo(indice);
    }
};
