#include "JuegoBlackjack.h"
#include <iostream>
using namespace std;


/**
 * @brief Constructor por defecto de la clase JuegoBlackjack.
 *
 * Inicializa jugador, croupier y mazo con sus constructores por defecto
 * (implicitamente) y establece juegoFinalizado en false.
 */
JuegoBlackjack::JuegoBlackjack(){
    juegoFinalizado = false;
}


/**
 * @brief Bucle principal del juego.
 *
 * Muestra el encabezado de bienvenida y, mientras juegoFinalizado sea
 * false, ejecuta el ciclo de una ronda:
 * 1. Verifica que el jugador tenga saldo disponible.
 * 2. Solicita y valida la apuesta por consola.
 * 3. Baraja el mazo y reparte las cartas iniciales (repartirInicial()).
 * 4. Muestra la mano del jugador y la carta visible del crupier.
 * 5. Si el jugador saca 21 de entrada gana automaticamente; en caso
 *    contrario ejecuta turnoJugador() y, si no se paso de 21,
 *    turnoCroupier().
 * 6. Determina el ganador de la ronda (determinarGanador()).
 * 7. Pregunta si desea jugar otra ronda; si es asi llama a
 *    reiniciarJuego(), de lo contrario finaliza el juego.
 *
 * Tambien maneja de forma robusta el fin de la entrada estandar (EOF) o
 * entradas invalidas, finalizando el juego de forma controlada.
 */
void JuegoBlackjack::iniciarJuego(){
    cout << "==============================" << endl;
    cout << "   BIENVENIDO AL BLACKJACK" << endl;
    cout << "==============================" << endl;

    while(!juegoFinalizado){

        if(jugador.getSaldo() <= 0){
            cout << "\nNo tienes saldo suficiente para continuar. Fin del juego." << endl;
            juegoFinalizado = true;
            break;
        }

        cout << "\nSaldo actual: $" << jugador.getSaldo() << endl;
        cout << "Ingrese el valor de su apuesta: $";
        float apuesta;
        cin >> apuesta;
        if(cin.eof() || cin.fail()){
            cout << "\nEntrada finalizada. Fin del juego." << endl;
            juegoFinalizado = true;
            break;
        }
        while(apuesta <= 0 || apuesta > jugador.getSaldo()){
            cout << "Apuesta invalida. Ingrese un valor entre 1 y " << jugador.getSaldo() << ": $";
            cin >> apuesta;
            if(cin.eof() || cin.fail()){
                cout << "\nEntrada finalizada. Fin del juego." << endl;
                juegoFinalizado = true;
                break;
            }
        }
        if(juegoFinalizado) break;
        jugador.realizarApuesta(apuesta);

        mazo.barajar();
        repartirInicial();

        cout << "\n--- Mano del jugador ---" << endl;
        jugador.mostrarMano();
        cout << "Total jugador: " << jugador.calcularMano() << endl;

        cout << "\n--- Mano del croupier (una carta oculta) ---" << endl;
        cout << "[Carta oculta] + 1 carta visible" << endl;

        if(jugador.calcularMano() == 21){
            cout << "\nBlackjack! El jugador gana con 21 en el reparto inicial." << endl;
        } else {
            turnoJugador();
            if(jugador.calcularMano() <= 21){
                turnoCroupier();
            }
        }

        determinarGanador();

        cout << "\n¿Desea jugar otra ronda? (S/N): ";
        char respuesta;
        cin >> respuesta;
        if(cin.eof() || cin.fail()){
            cout << "\nEntrada finalizada. Fin del juego." << endl;
            juegoFinalizado = true;
            break;
        }
        if(respuesta == 'S' || respuesta == 's'){
            reiniciarJuego();
        } else {
            juegoFinalizado = true;
            cout << "\nGracias por jugar. Saldo final: $" << jugador.getSaldo() << endl;
        }
    }
}


/**
 * @brief Realiza el reparto inicial de la ronda.
 *
 * Entrega, alternando entre jugador y crupier, 2 cartas a cada uno
 * (tomadas del mazo mediante Mazo::repartirCarta()).
 */
void JuegoBlackjack::repartirInicial(){
    for(int i = 0; i < 2; i++){
        jugador.pedirCarta(mazo.repartirCarta());
        croupier.pedirCarta(mazo.repartirCarta());
    }
}


/**
 * @brief Ejecuta el turno del jugador.
 *
 * Mientras la mano del jugador sume menos de 21, pregunta (a traves de
 * Jugador::decidirOtraCarta()) si desea pedir otra carta; si la
 * respuesta es afirmativa reparte una carta adicional y muestra la mano
 * actualizada, de lo contrario finaliza el turno. Si el jugador supera
 * 21, informa que pierde la ronda.
 */
void JuegoBlackjack::turnoJugador(){
    bool continuar = true;
    while(continuar && jugador.calcularMano() < 21){
        cout << "\n¿Desea pedir otra carta? (S/N): ";
        if(jugador.decidirOtraCarta()){
            jugador.pedirCarta(mazo.repartirCarta());
            cout << "Carta recibida. Mano actual: ";
            jugador.mostrarMano();
            cout << "Total: " << jugador.calcularMano() << endl;
        } else {
            continuar = false;
        }
    }

    if(jugador.calcularMano() > 21){
        cout << "\nEl jugador se paso de 21. ¡Pierde la ronda!" << endl;
    }
}


/**
 * @brief Ejecuta el turno del crupier.
 *
 * Revela y muestra la mano del crupier, y pide cartas automaticamente
 * (Croupier::debePedirCarta()) mientras su total sea menor a 17. Si el
 * crupier supera 21, informa que se paso.
 */
void JuegoBlackjack::turnoCroupier(){
    cout << "\n--- Turno del croupier ---" << endl;
    cout << "Mano revelada: ";
    croupier.mostrarMano();
    cout << "Total croupier: " << croupier.calcularMano() << endl;

    while(croupier.debePedirCarta()){
        croupier.pedirCarta(mazo.repartirCarta());
        cout << "El croupier pide carta. Mano actual: ";
        croupier.mostrarMano();
        cout << "Total: " << croupier.calcularMano() << endl;
    }

    if(croupier.calcularMano() > 21){
        cout << "\n¡El croupier se paso de 21!" << endl;
    }
}


/**
 * @brief Determina el resultado de la ronda y actualiza el saldo del jugador.
 *
 * Compara el total del jugador contra el del crupier:
 * - Si el jugador se paso de 21, pierde (no recibe nada).
 * - Si el crupier se paso de 21 o el jugador tiene un total mayor,
 *   el jugador gana y recibe el doble de su apuesta.
 * - Si ambos totales son iguales, es un empate (push) y se le devuelve
 *   la apuesta al jugador.
 * - En cualquier otro caso, el jugador pierde la ronda.
 */
void JuegoBlackjack::determinarGanador(){
    int totalJugador = jugador.calcularMano();
    int totalCroupier = croupier.calcularMano();
    float apuesta = jugador.getApuesta();

    cout << "\n=== RESULTADO DE LA RONDA ===" << endl;
    cout << "Jugador: " << totalJugador << " | Croupier: " << totalCroupier << endl;

    if(totalJugador > 21){
        cout << "Resultado: PIERDE el jugador (se paso de 21)." << endl;
    } else if(totalCroupier > 21 || totalJugador > totalCroupier){
        cout << "Resultado: GANA el jugador." << endl;
        jugador.modificarSaldo(apuesta * 2);
    } else if(totalJugador == totalCroupier){
        cout << "Resultado: EMPATE (push). Se devuelve la apuesta." << endl;
        jugador.modificarSaldo(apuesta);
    } else {
        cout << "Resultado: PIERDE el jugador." << endl;
    }
}


/**
 * @brief Reinicia el estado de la partida para comenzar una nueva ronda.
 *
 * Conserva el saldo actual del jugador (restandole 1000, valor con el
 * que se reinicializa el nuevo objeto Jugador, para que el saldo total
 * quede igual al que tenia antes del reinicio), crea nuevas instancias
 * de Croupier y Mazo, y deja juegoFinalizado en false.
 */
void JuegoBlackjack::reiniciarJuego(){
    float saldoActual = jugador.getSaldo();
    jugador = Jugador();
    jugador.modificarSaldo(saldoActual - 1000);
    croupier = Croupier();
    mazo = Mazo();
    juegoFinalizado = false;
}
