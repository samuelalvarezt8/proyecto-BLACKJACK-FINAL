#include "Participante.h"
#include <iostream>
using namespace std;

/**
 * @brief Constructor por defecto de la clase Participante.
 *
 * Inicializa la mano vacia (cantidadCartas = 0) y la suma de la mano en 0.
 */
Participante::Participante(){cantidadCartas=0;sumaMano=0;}

/**
 * @brief Añade una carta a la mano del participante.
 * @param carta Carta que se agrega a la mano.
 */
void Participante::pedirCarta(Carta carta){mano[cantidadCartas++]=carta;}

/**
 * @brief Recalcula y retorna la suma total de puntos de la mano actual,
 *        sumando el valor nominal de cada carta que posee el participante.
 * @return Suma de los valores nominales de todas las cartas en mano.
 */
int Participante::calcularMano(){sumaMano=0;for(int i=0;i<cantidadCartas;i++)sumaMano+=mano[i].obtenerValor();return sumaMano;}

/**
 * @brief Imprime por consola el valor de cada carta de la mano, separados
 *        por espacios, seguido de un salto de linea.
 */
void Participante::mostrarMano() const{for(int i=0;i<cantidadCartas;i++)cout<<mano[i].obtenerValor()<<" ";cout<<endl;}
