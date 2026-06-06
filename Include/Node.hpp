/*
 * Archivo: Node.hpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Declaración de la clase Node y del tipo enumerado NodeType. Un Node
 *   representa un elemento de la red simulada, como un PC, un router o un
 *   servidor. El fichero define los atributos principales del nodo, como su
 *   identificador, nombre, tipo, posición y radio visual, además de las
 *   operaciones públicas para consultar y modificar su estado.
 */

#ifndef NODE_HPP
#define NODE_HPP

// Incluimos string porque el nodo tiene un nombre.
#include <string>

// Incluimos Punto porque el nodo guarda una posición.
#include "Punto.hpp"

using namespace std;

// Tipo enumerado que indica los tipos de nodo que existen.
// Así evitamos usar strings como "PC", "Router", "Server" constantemente.
enum NodeType { 
    PC, 
    Router, 
    Server 
};

// Clase que representa un nodo de la red.
// Un nodo puede ser un PC, un router o un servidor.
class Node {
private:
    // Identificador único del nodo.
    int id;

    // Nombre visible del nodo, por ejemplo "PC1".
    string name;

    // Tipo del nodo: PC, Router o Server.
    NodeType type;

    // Posición del nodo en pantalla.
    Punto position;

    // Radio del círculo con el que se dibuja el nodo.
    float radius;

public:
    // Constructor de Node.
    //
    // Parámetros:
    //   id   -> identificador único
    //   name -> nombre del nodo
    //   type -> tipo del nodo
    //   x, y -> posición inicial
    Node(int id, const string& name, NodeType type, float x, float y);

    // Devuelve el id del nodo.
    int getId() const;

    // Devuelve el nombre del nodo.
    string getName() const;

    // Devuelve el tipo del nodo.
    NodeType getType() const;

    // Devuelve la posición del nodo.
    Punto getPosition() const;

    // Devuelve el radio visual del nodo.
    float getRadius() const;

    // Cambia la posición del nodo.
    // Se usa al arrastrar nodos con el ratón.
    void setPosition(float x, float y);

    // Comprueba si un punto de la pantalla cae dentro del círculo del nodo.
    // Se usa para detectar clics sobre nodos.
    bool containsPoint(float x, float y) const;
};

#endif