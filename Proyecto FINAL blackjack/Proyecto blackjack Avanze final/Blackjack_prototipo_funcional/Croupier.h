#ifndef CROUPIER_H
#define CROUPIER_H
#include "Participante.h"

/**
 * @class Croupier
 * @brief Representa al crupier (la banca) del Blackjack.
 *
 * Hereda de Participante y añade la regla de decision automatica que
 * determina si el crupier debe seguir pidiendo cartas (se planta en 17).
 */
class Croupier: public Participante{
public:
    /**
     * @brief Constructor por defecto. Crea un crupier con la mano vacia.
     */
    Croupier();

    /**
     * @brief Determina si el crupier debe pedir otra carta segun la regla
     *        estandar del Blackjack (pedir mientras su mano sume menos de 17).
     * @return true si la suma de la mano es menor a 17, false en caso contrario.
     */
    bool debePedirCarta();
};
#endif
