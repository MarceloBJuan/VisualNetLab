/*
 * Archivo: Node.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Implementación de la clase Node. Este fichero define el constructor y los
 *   métodos que permiten obtener información del nodo, modificar su posición
 *   y comprobar si un punto de la pantalla se encuentra dentro de su área.
 *   Esta última operación será útil para detectar clics del ratón sobre nodos.
 */

#include "../include/Node.hpp"
#include <cmath>

using namespace std;

// Constructor de la clase Node.
// Crea un nodo con:
//   - id: identificador único del nodo
//   - name: nombre del nodo, por ejemplo "PC1"
//   - type: tipo del nodo, por ejemplo PC, Router o Server
//   - x, y: posición inicial del nodo en la ventana
Node::Node(int id, const string& name, NodeType type, float x, float y) {
    // Guardamos el identificador del nodo.
    this->id = id;

    // Guardamos el nombre del nodo.
    this->name = name;

    // Guardamos el tipo del nodo.
    this->type = type;

    // Creamos un Punto con las coordenadas recibidas.
    // Este punto representa la posición del nodo en pantalla.
    this->position = Punto(x, y);

    // Guardamos el radio visual del nodo.
    // El nodo se dibujará como un círculo de radio 35.
    this->radius = 35;
}

// Devuelve el identificador del nodo.
int Node::getId() const {
    return id;
}

// Devuelve el nombre del nodo.
string Node::getName() const {
    return name;
}

// Devuelve el tipo del nodo.
// Puede ser PC, Router o Server.
NodeType Node::getType() const {
    return type;
}

// Devuelve la posición del nodo.
// La posición se devuelve como un objeto Punto.
Punto Node::getPosition() const {
    return position;
}

// Devuelve el radio visual del nodo.
float Node::getRadius() const {
    return radius;
}

// Cambia la posición del nodo.
// Se usa, por ejemplo, cuando arrastramos un nodo con el ratón.
void Node::setPosition(float x, float y) {
    position.set(x, y);
}

// Comprueba si un punto de la pantalla está dentro del nodo.
// Se usa para saber si el usuario ha hecho clic encima del círculo.
//
// Recibe:
//   - x, y: posición del ratón
//
// Devuelve:
//   - true si el punto está dentro del círculo
//   - false si está fuera
bool Node::containsPoint(float x, float y) const {
    // Calculamos la diferencia horizontal entre el clic y el centro del nodo.
    float dx = x - position.getX();

    // Calculamos la diferencia vertical entre el clic y el centro del nodo.
    float dy = y - position.getY();

    // Calculamos la distancia entre el punto del clic y el centro del nodo.
    // Fórmula: distancia = raíz(dx^2 + dy^2)
    float distance = sqrt(dx * dx + dy * dy);

    // Si la distancia es menor o igual que el radio,
    // significa que el punto está dentro del círculo.
    return distance <= radius;
}