#ifndef JUEGOBLACKJACK_H
#define JUEGOBLACKJACK_H
#include "Jugador.h"
#include "Croupier.h"
#include "Mazo.h"

/**
 * @class JuegoBlackjack
 * @brief Clase controladora que orquesta el flujo completo de una partida
 *        de Blackjack (bucle principal, apuestas, turnos y resultado).
 *
 * Coordina las interacciones entre el Jugador, el Croupier y el Mazo, y
 * contiene la logica de control del juego: menu por consola, reparto de
 * cartas, turno del jugador, turno del crupier y determinacion del
 * ganador de cada ronda.
 */
class JuegoBlackjack{
private:
    /** Jugador humano de la partida. */
    Jugador jugador;
    /** Crupier (banca) de la partida. */
    Croupier croupier;
    /** Mazo de cartas utilizado durante la partida. */
    Mazo mazo;
    /** Indica si el juego ha finalizado (true) o continua activo (false). */
    bool juegoFinalizado;
public:
    /**
     * @brief Constructor por defecto.
     *
     * Inicializa la partida con juegoFinalizado en false.
     */
    JuegoBlackjack();

    /**
     * @brief Bucle principal del juego.
     *
     * Muestra el mensaje de bienvenida y repite, mientras el jugador
     * tenga saldo y desee continuar: solicita la apuesta, baraja y
     * reparte las cartas iniciales, ejecuta el turno del jugador y (si
     * corresponde) el del crupier, determina el ganador de la ronda y
     * pregunta si se desea jugar otra ronda.
     */
    void iniciarJuego();

    /**
     * @brief Realiza el reparto inicial de la ronda: entrega 2 cartas al
     *        jugador y 2 cartas al crupier, alternando entre ambos.
     */
    void repartirInicial();

    /**
     * @brief Ejecuta el turno del jugador: pregunta repetidamente si
     *        desea pedir otra carta hasta que decida plantarse o su mano
     *        supere (o alcance) 21.
     */
    void turnoJugador();

    /**
     * @brief Ejecuta el turno del crupier: revela su mano y pide cartas
     *        de forma automatica mientras su total sea menor a 17.
     */
    void turnoCroupier();

    /**
     * @brief Compara los totales del jugador y del crupier al final de la
     *        ronda, anuncia el resultado por consola y actualiza el saldo
     *        del jugador segun corresponda (victoria, empate/push o
     *        derrota).
     */
    void determinarGanador();

    /**
     * @brief Reinicia el estado de la partida para una nueva ronda: crea
     *        un nuevo Jugador, Croupier y Mazo, conservando el saldo
     *        actual del jugador, y deja juegoFinalizado en false.
     */
    void reiniciarJuego();
};
#endif
