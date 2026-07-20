#include "Croupier.h"

/**
 * @brief Constructor por defecto de la clase Croupier.
 *
 * No requiere inicializacion adicional; la mano vacia se hereda del
 * constructor de Participante.
 */
Croupier::Croupier(){}

/**
 * @brief Aplica la regla fija del crupier: pedir carta mientras el total
 *        de su mano sea menor a 17.
 * @return true si debe pedir otra carta, false si debe plantarse.
 */
bool Croupier::debePedirCarta(){return calcularMano()<17;}
