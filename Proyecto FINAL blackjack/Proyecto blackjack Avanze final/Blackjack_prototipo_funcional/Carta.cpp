#include "Carta.h"

/**
 * @brief Constructor por defecto de la clase Carta.
 *
 * Inicializa la carta con un valor nominal de 0 (carta vacia/no asignada).
 */
Carta::Carta(){valorNominal=0;}

/**
 * @brief Constructor parametrizado de la clase Carta.
 * @param valor Valor nominal que se asignara a la carta (segun las reglas del Blackjack).
 */
Carta::Carta(int valor){valorNominal=valor;}

/**
 * @brief Obtiene el valor nominal de la carta.
 * @return Valor entero de la carta.
 */
int Carta::obtenerValor() const{return valorNominal;}
