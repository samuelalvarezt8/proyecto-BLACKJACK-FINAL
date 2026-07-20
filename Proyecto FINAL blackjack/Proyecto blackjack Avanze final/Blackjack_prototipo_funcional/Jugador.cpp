/**
 * @file Jugador.cpp
 * @brief Implementacion de la logica del jugador humano, sus apuestas y decisiones.
 */
#include "Jugador.h"
#include <iostream>
#include <limits>
#include <stdexcept>

using namespace std;

/**
 * @brief Constructor de la clase Jugador. Inicializa el saldo por defecto en 1000.
 */
Jugador::Jugador(){
    saldo=1000;
    apuesta=0;
    blackjack=false;
}

/**
 * @brief Asigna la apuesta actual y la resta del saldo disponible.
 * @param valor Cantidad de dinero a apostar.
 */
void Jugador::realizarApuesta(float valor){
    if(valor < 0) {
        throw invalid_argument("La apuesta no puede ser negativa.");
    }
    if(valor > saldo) {
        throw invalid_argument("Saldo insuficiente para esta apuesta.");
    }
    apuesta=valor;
    saldo-=valor;
}

/**
 * @brief Pregunta al usuario si desea tomar una carta extra en su turno.
 *        Valida estrictamente que el usuario ingrese 'S' o 'N'.
 * @return true si el usuario digita 'S' o 's', false si digita 'N' o 'n'.
 */
bool Jugador::decidirOtraCarta(){
    char o;
    bool entradaValida = false;
    
    // Ciclo robusto para evitar errores de consola
    while (!entradaValida) {
        cout << "Â¿Desea pedir otra carta? (S/N): ";
        cin >> o;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida. Intente de nuevo." << endl;
        } else if (o == 'S' || o == 's') {
            return true;
        } else if (o == 'N' || o == 'n') {
            return false;
        } else {
            cout << "[ERROR] Por favor, ingrese unicamente 'S' o 'N'." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    return false;
}

/**
 * @brief Retorna el saldo actual disponible del jugador.
 */
float Jugador::getSaldo() const{
    return saldo;
}

/**
 * @brief Suma una cantidad de ganancias al saldo actual del jugador.
 * @param c Cantidad de dinero ganado en la ronda.
 */
void Jugador::modificarSaldo(float c){
    saldo+=c;
}

/**
 * @brief Retorna la apuesta que el jugador realizo en la ronda actual.
 */
float Jugador::getApuesta() const{
    return apuesta;
}