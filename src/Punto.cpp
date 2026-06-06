/*
 * Archivo: Punto.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Implementación de la clase Punto. Este fichero define los constructores y
 *   métodos necesarios para consultar y modificar las coordenadas X e Y de un
 *   punto en el plano. Se utiliza como tipo auxiliar para almacenar posiciones
 *   de nodos dentro de la red simulada.
 */

#include "../include/Punto.hpp"

// Constructor por defecto.
// Crea un punto en la posición (0, 0).
Punto::Punto() {
    x = 0;
    y = 0;
}

// Constructor con parámetros.
// Crea un punto en la posición indicada por los valores x e y.
Punto::Punto(float x, float y) {
    // this->x se refiere al atributo privado x de la clase.
    // x se refiere al parámetro recibido por el constructor.
    this->x = x;

    // this->y se refiere al atributo privado y de la clase.
    // y se refiere al parámetro recibido por el constructor.
    this->y = y;
}

// Devuelve la coordenada X del punto.
// const indica que este método no modifica el objeto.
float Punto::getX() const {
    return x;
}

// Devuelve la coordenada Y del punto.
// const indica que este método no modifica el objeto.
float Punto::getY() const {
    return y;
}

// Modifica solo la coordenada X del punto.
void Punto::setX(float x) {
    this->x = x;
}

// Modifica solo la coordenada Y del punto.
void Punto::setY(float y) {
    this->y = y;
}

// Modifica las dos coordenadas del punto a la vez.
void Punto::set(float x, float y) {
    this->x = x;
    this->y = y;
}