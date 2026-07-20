#ifndef JUGADOR_H
#define JUGADOR_H
#include "Participante.h"

/**
 * @class Jugador
 * @brief Representa al jugador humano de la partida de Blackjack.
 *
 * Hereda de Participante y añade el manejo del saldo disponible, la
 * apuesta realizada en la ronda actual y la interaccion con el usuario
 * para decidir si pide otra carta.
 */
class Jugador: public Participante{
private:
    /** Saldo (dinero) disponible del jugador. Inicia en 1000. */
    float saldo;
    /** Monto apostado en la ronda actual. */
    float apuesta;
    /** Indica si el jugador obtuvo blackjack (reservado para uso futuro). */
    bool blackjack;
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa saldo en 1000, apuesta en 0 y blackjack en false.
     */
    Jugador();

    /**
     * @brief Asigna la apuesta actual y la resta del saldo disponible.
     * @param valor Cantidad de dinero a apostar.
     * @throws std::invalid_argument si el valor es negativo o mayor al saldo disponible.
     */
    void realizarApuesta(float valor);

    /**
     * @brief Pregunta al usuario por consola si desea pedir otra carta,
     *        validando estrictamente que la respuesta sea 'S' o 'N'.
     * @return true si el usuario responde 'S'/'s', false si responde 'N'/'n'.
     */
    bool decidirOtraCarta();

    /**
     * @brief Consulta el saldo actual del jugador.
     * @return Saldo disponible.
     */
    float getSaldo() const;

    /**
     * @brief Modifica (incrementa) el saldo del jugador, tipicamente al
     *        recibir las ganancias o la devolucion de una ronda.
     * @param c Cantidad de dinero a sumar al saldo.
     */
    void modificarSaldo(float c);

    /**
     * @brief Consulta el monto apostado en la ronda actual.
     * @return Valor de la apuesta actual.
     */
    float getApuesta() const;
};
#endif
