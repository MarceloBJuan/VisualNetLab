/*
 * Archivo: Punto.hpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Declaración de la clase Punto, utilizada para representar una posición
 *   bidimensional dentro de la ventana de simulación. Esta clase almacena las
 *   coordenadas X e Y de un objeto visual, como un nodo de red, sin depender
 *   directamente de la librería gráfica SFML. De esta forma, el modelo lógico
 *   del programa queda separado de la parte visual.
 */

#ifndef PUNTO_HPP
#define PUNTO_HPP

// Clase sencilla que representa un punto en 2D.
// Sirve para guardar posiciones en la pantalla.
class Punto {
private:
    // Coordenada horizontal.
    float x;

    // Coordenada vertical.
    float y;

public:
    // Constructor por defecto.
    // Crea el punto en (0, 0).
    Punto();

    // Constructor con parámetros.
    // Crea el punto en la posición (x, y).
    Punto(float x, float y);

    // Devuelve la coordenada X.
    // const indica que no modifica el objeto.
    float getX() const;

    // Devuelve la coordenada Y.
    // const indica que no modifica el objeto.
    float getY() const;

    // Modifica la coordenada X.
    void setX(float x);

    // Modifica la coordenada Y.
    void setY(float y);

    // Modifica las dos coordenadas a la vez.
    void set(float x, float y);
};

#endif