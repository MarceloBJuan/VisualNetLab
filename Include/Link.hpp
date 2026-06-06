/*
 * Archivo: Link.hpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Declaración de la clase Link, que representa una conexión entre dos nodos
 *   de la red simulada. Cada enlace almacena el identificador del nodo origen,
 *   el identificador del nodo destino, el coste asociado al enlace y una
 *   latencia simulada. Esta clase forma parte del modelo lógico de la red y
 *   será utilizada posteriormente para representar grafos y calcular rutas.
 */

#ifndef LINK_HPP
#define LINK_HPP

using namespace std;

// Clase que representa un enlace entre dos nodos.
// En teoría de grafos, esto sería una arista.
class Link {
private:
    // Id del nodo origen.
    // Guardamos ids en vez de nodos completos para evitar copias innecesarias.
    int fromId;

    // Id del nodo destino.
    int toId;

    // Coste del enlace.
    // Más adelante se utilizará en Dijkstra.
    int cost;

    // Latencia simulada del enlace.
    // Representa el retraso de la conexión, por ejemplo 10ms, 20ms, etc.
    int latency;

public:
    // Constructor del enlace.
    //
    // Parámetros:
    //   fromId  -> id del nodo origen
    //   toId    -> id del nodo destino
    //   cost    -> coste del enlace
    //   latency -> latencia simulada
    Link(int fromId, int toId, int cost, int latency);

    // Devuelve el id del nodo origen.
    int getFromId() const;

    // Devuelve el id del nodo destino.
    int getToId() const;

    // Devuelve el coste del enlace.
    int getCost() const;

    // Devuelve la latencia del enlace.
    int getLatency() const;
};

#endif