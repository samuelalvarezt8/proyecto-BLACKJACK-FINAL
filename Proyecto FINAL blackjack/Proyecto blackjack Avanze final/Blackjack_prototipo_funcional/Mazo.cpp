#include "Mazo.h"
#include <cstdlib>
#include <ctime>
using namespace std;


/**
 * @brief Constructor por defecto de la clase Mazo.
 *
 * Inicializa las 52 cartas del mazo asignando a cada uno de los 4 palos
 * los valores {2,3,4,5,6,7,8,9,10,10,10,10,11} (numericas, figuras = 10
 * y As = 11), y deja cartasRestantes en 52.
 */
Mazo::Mazo(){
    int valoresPorPalo[13] = {2,3,4,5,6,7,8,9,10,10,10,10,11};
    int indice = 0;
    for(int palo = 0; palo < 4; palo++){
        for(int rango = 0; rango < 13; rango++){
            cartas[indice] = Carta(valoresPorPalo[rango]);
            indice++;
        }
    }
    cartasRestantes = 52;
}


/**
 * @brief Mezcla las cartas del mazo utilizando el algoritmo Fisher-Yates
 *        y reinicia cartasRestantes a 52.
 *
 * La semilla de la funcion rand() se inicializa con la hora actual
 * unicamente la primera vez que se llama a este metodo (variable
 * estatica semillaInicializada).
 */
void Mazo::barajar(){
    static bool semillaInicializada = false;
    if(!semillaInicializada){
        srand(static_cast<unsigned int>(time(0)));
        semillaInicializada = true;
    }
    for(int i = 51; i > 0; i--){
        int j = rand() % (i + 1);
        Carta temp = cartas[i];
        cartas[i] = cartas[j];
        cartas[j] = temp;
    }
    cartasRestantes = 52;
}


/**
 * @brief Reparte (entrega) la carta superior del mazo.
 *
 * Si no quedan cartas disponibles (cartasRestantes <= 0), el mazo se
 * vuelve a barajar automaticamente antes de entregar la carta, evitando
 * que el juego se quede sin cartas para repartir.
 * @return La carta repartida.
 */
Carta Mazo::repartirCarta(){
    if(cartasRestantes <= 0){
        barajar();
    }
    cartasRestantes--;
    return cartas[cartasRestantes];
}


/**
 * @brief Retorna la cantidad de cartas que aun no han sido repartidas.
 * @return Numero de cartas restantes en el mazo.
 */
int Mazo::obtenerCartasRestantes() const{
    return cartasRestantes;
}
