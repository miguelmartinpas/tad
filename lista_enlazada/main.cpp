#include <iostream>
#include <utility> // Para std::move
#include "listaEnlazadaSimple.cpp";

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

    return 0;
}
