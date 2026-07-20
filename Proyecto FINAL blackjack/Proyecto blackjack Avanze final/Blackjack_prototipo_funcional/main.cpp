/**
 
@file main.cpp
@brief Archivo principal que orquesta la ejecucion del juego y las pruebas unitarias.*/
#include "JuegoBlackjack.h"
#include "Carta.h"
#include "Jugador.h"
#include <iostream>
#include <cassert>    // Para las pruebas unitarias
#include <stdexcept>  // Para atrapar excepciones

using namespace std;

// --- PUNTO 2: PRUEBAS UNITARIAS ---
/**
 * @brief Ejecuta pruebas unitarias basicas sobre metodos clave del proyecto.
 *
 * Verifica, mediante assert():
 * - Que el constructor parametrizado de Carta asigne correctamente el
 *   valor nominal (Carta::obtenerValor()).
 * - Que el constructor de Jugador inicialice el saldo en 1000
 *   (Jugador::getSaldo()).
 *
 * Si alguna asercion falla, el programa termina abruptamente indicando
 * el mensaje de error asociado.
 */
void ejecutarPruebasUnitarias() {
    cout << "[SISTEMA] Ejecutando pruebas unitarias de los metodos clave..." << endl;

    // Prueba 1: Verificar que el constructor de Carta asigne bien el valor
    Carta cartaPrueba(10);
    assert(cartaPrueba.obtenerValor() == 10 && "Fallo al asignar el valor a la carta");

    // Prueba 2: Verificar el saldo inicial del Jugador
    Jugador jugadorPrueba;
    assert(jugadorPrueba.getSaldo() == 1000 && "Fallo: El saldo inicial no es 1000");

    cout << "[SISTEMA] Pruebas unitarias aprobadas correctamente.\n\n";
}

/**
 * @brief Punto de entrada del programa.
 *
 * Ejecuta primero las pruebas unitarias (ejecutarPruebasUnitarias()) y
 * luego crea e inicia una partida de Blackjack a traves de la clase
 * controladora JuegoBlackjack. Cualquier excepcion lanzada durante la
 * partida (por ejemplo, por Jugador::realizarApuesta()) es capturada
 * aqui para evitar que el programa termine de forma abrupta.
 * @return 0 si el programa finaliza correctamente.
 */
int main() {
    // 1. Correr pruebas unitarias (Requisito de la rubrica)
    ejecutarPruebasUnitarias();

    // 2. Iniciar el programa utilizando la Clase Controladora
    try {
        JuegoBlackjack partida;
        partida.iniciarJuego();
    } 
    // 3. Atrapar errores para que el programa no colapse abruptamente
    catch (const exception& e) {
        cerr << "[ERROR FATAL] Ocurrio un problema en la ejecucion: " << e.what() << endl;
    } catch (...) {
        cerr << "[ERROR FATAL] Ocurrio un error desconocido." << endl;
    }

    return 0;
}