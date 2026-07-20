#ifndef PARTICIPANTE_H
#define PARTICIPANTE_H
#include "Carta.h"

/**
 * @class Participante
 * @brief Clase base que representa a cualquier participante de la partida
 *        (jugador humano o crupier) y su mano de cartas.
 *
 * Encapsula el comportamiento comun a todos los participantes: recibir
 * cartas, calcular el total de puntos de la mano y mostrarla en pantalla.
 * Las clases Jugador y Croupier heredan de Participante y agregan su
 * comportamiento especifico.
 */
class Participante{
protected:
    /** Arreglo de cartas que conforman la mano actual (capacidad maxima de 12 cartas). */
    Carta mano[12];
    /** Cantidad de cartas que el participante tiene actualmente en la mano. */
    int cantidadCartas;
    /** Suma total de puntos de la mano, calculada por calcularMano(). */
    int sumaMano;
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa la mano vacia (cantidadCartas = 0) y la suma en 0.
     */
    Participante();

    /**
     * @brief Agrega una carta a la mano del participante.
     * @param carta Carta que se añade a la mano.
     */
    void pedirCarta(Carta carta);

    /**
     * @brief Calcula el total de puntos de la mano actual.
     * @return Suma de los valores nominales de todas las cartas en mano.
     */
    int calcularMano();

    /**
     * @brief Muestra por consola el valor de cada carta que hay en la mano.
     */
    void mostrarMano() const;
};
#endif
