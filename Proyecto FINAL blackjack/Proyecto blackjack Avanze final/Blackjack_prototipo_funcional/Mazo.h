#ifndef MAZO_H
#define MAZO_H
#include "Carta.h"

/**
 * @class Mazo
 * @brief Representa el mazo (baraja) de 52 cartas utilizado durante la partida.
 *
 * Se encarga de construir el conjunto de cartas segun los valores del
 * Blackjack, mezclarlas aleatoriamente y repartirlas una a una durante
 * el juego.
 */
class Mazo{
private:
    /** Arreglo fijo con las 52 cartas del mazo. */
    Carta cartas[52];
    /** Cantidad de cartas que aun no han sido repartidas. */
    int cartasRestantes;
public:
    /**
     * @brief Constructor por defecto.
     *
     * Construye las 52 cartas del mazo (4 palos x 13 valores: numericas
     * 2-10, figuras J/Q/K con valor 10 y As con valor 11) y deja el mazo
     * listo con cartasRestantes = 52.
     */
    Mazo();

    /**
     * @brief Mezcla aleatoriamente las cartas del mazo (algoritmo Fisher-Yates)
     *        y reinicia el contador de cartas restantes a 52.
     *
     * La semilla del generador de numeros aleatorios se inicializa
     * unicamente la primera vez que se invoca este metodo.
     */
    void barajar();

    /**
     * @brief Entrega la siguiente carta disponible del mazo.
     *
     * Si no quedan cartas disponibles, el mazo se vuelve a barajar
     * automaticamente antes de entregar la carta.
     * @return La carta repartida.
     */
    Carta repartirCarta();

    /**
     * @brief Consulta cuantas cartas quedan disponibles para repartir.
     * @return Numero de cartas restantes en el mazo.
     */
    int obtenerCartasRestantes() const;
};
#endif
