/*
 * Archivo: Link.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Implementación de la clase Link. Este fichero define el constructor y los
 *   métodos de consulta que permiten obtener los identificadores de los nodos
 *   conectados, el coste del enlace y su latencia. Los enlaces se usarán para
 *   dibujar conexiones entre nodos y para aplicar algoritmos de grafos como
 *   BFS o Dijkstra en fases posteriores del proyecto.
 */

#include "../include/Link.hpp"

using namespace std;

// Constructor de la clase Link.
// Crea un enlace entre dos nodos de la red.
//
// Parámetros:
//   fromId  -> id del nodo origen
//   toId    -> id del nodo destino
//   cost    -> coste del enlace
//   latency -> latencia simulada del enlace
Link::Link(int fromId, int toId, int cost, int latency) {
    // Guardamos el id del nodo origen.
    this->fromId = fromId;

    // Guardamos el id del nodo destino.
    this->toId = toId;

    // Guardamos el coste del enlace.
    // Este valor será útil para algoritmos como Dijkstra.
    this->cost = cost;

    // Guardamos la latencia simulada del enlace.
    // Más adelante puede representar el retardo de la conexión.
    this->latency = latency;
}

// Devuelve el id del nodo origen del enlace.
int Link::getFromId() const {
    return fromId;
}

// Devuelve el id del nodo destino del enlace.
int Link::getToId() const {
    return toId;
}

// Devuelve el coste del enlace.
int Link::getCost() const {
    return cost;
}

// Devuelve la latencia simulada del enlace.
int Link::getLatency() const {
    return latency;
}