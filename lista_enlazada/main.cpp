#include <iostream>
#include <utility> // Para std::move
#include "vector.cpp"

/**
 * @brief Provoca una fuga de memoria intencionada para probar LeakSanitizer.
 * Reserva un nodo con new y nunca lo libera con delete.
 */
void provocarFugaDeMemoria() {
    Nodo* nodoPerdido = new Nodo(999);
    std::cout << "Nodo reservado y perdido: " << nodoPerdido->getDato() << std::endl;
}

int main() {
    Lista l1;
    l1.insertarElemento(10);
    l1.insertarElemento(20);
    l1.insertarElemento(30);

    Lista l2;
    l2.insertarElemento(100);
    
    // Asignación por copia manual (sin swap)
    l2 = l1; 
    std::cout << "Lista L2 asignada por copia: ";
    l2.imprimirLista();

    // Asignación por movimiento manual
    Lista l3;
    l3 = std::move(l1);
    std::cout << "Lista L3 asignada por movimiento: ";
    l3.imprimirLista();

    // provocarFugaDeMemoria();

    Vector v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    std::cout << "Vector: ";
    for (int i = 0; i < v.size(); i++) {
        std::cout << v[i] << " ";
    }
    std::cout << std::endl;

    v.insert(1, 15);
    std::cout << "Tras insert(1, 15): ";
    for (int i = 0; i < v.size(); i++) {
        std::cout << v[i] << " ";
    }
    std::cout << std::endl;

    v.erase(0);
    std::cout << "Tras erase(0): ";
    for (int i = 0; i < v.size(); i++) {
        std::cout << v[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "front=" << v.front()
              << " back=" << v.back()
              << " size=" << v.size() << std::endl;

    Vector copia = v;
    copia[0] = 99;
    std::cout << "Copia con copia[0]=99: ";
    for (int i = 0; i < copia.size(); i++) {
        std::cout << copia[i] << " ";
    }
    std::cout << std::endl;

    v.clear();
    std::cout << "Tras clear: empty=" << v.empty() << std::endl;

    return 0;
}
