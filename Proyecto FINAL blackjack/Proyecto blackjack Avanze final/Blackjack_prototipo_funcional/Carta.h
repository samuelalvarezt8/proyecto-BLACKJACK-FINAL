#ifndef CARTA_H
#define CARTA_H

/**
 * @class Carta
 * @brief Representa una carta individual de la baraja usada en el Blackjack.
 *
 * Cada objeto Carta almacena unicamente su valor nominal, es decir, el
 * puntaje que aporta a la mano de un participante segun las reglas del
 * Blackjack (cartas numericas de 2 a 10, figuras J/Q/K con valor 10 y
 * As con valor 11).
 */
class Carta{
private:
    /** Valor nominal (puntaje) de la carta. */
    int valorNominal;
public:
    /**
     * @brief Constructor por defecto.
     *
     * Crea una carta con valor nominal 0.
     */
    Carta();

    /**
     * @brief Constructor parametrizado.
     * @param valor Valor nominal que tendra la carta.
     */
    Carta(int valor);

    /**
     * @brief Consulta el valor nominal de la carta.
     * @return Valor entero de la carta.
     */
    int obtenerValor() const;
};
#endif
