/*
 * Archivo: Network.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Implementación de la clase Network. Este fichero define la lógica para
 *   almacenar nodos y enlaces, generar identificadores únicos para cada nodo,
 *   añadir nuevos elementos a la red, buscar nodos concretos, detectar nodos
 *   en una posición de la pantalla y mover nodos. Es una clase principal del
 *   modelo del programa, ya que representa internamente la topología de red
 *   que después será dibujada en pantalla.
 */

#include "../include/Network.hpp"

using namespace std;

// Constructor de la red.
// Inicializa el primer identificador disponible para los nodos.
Network::Network() {
    nextNodeId = 1;
}

// Añade un nuevo nodo a la red.
// Recibe:
//   - name: nombre del nodo, por ejemplo "PC1"
//   - type: tipo del nodo, por ejemplo PC, Router o Server
//   - x, y: posición inicial del nodo en la ventana
//
// Devuelve:
//   - el id asignado al nuevo nodo
int Network::addNode(const string& name, NodeType type, float x, float y) {
    // Guardamos el id que se va a asignar al nuevo nodo.
    int id = nextNodeId;

    // Creamos el nodo con ese id, nombre, tipo y posición.
    Node newNode(id, name, type, x, y);

    // Insertamos el nodo en el vector de nodos de la red.
    nodes.push_back(newNode);

    // Aumentamos el contador para que el siguiente nodo tenga otro id.
    nextNodeId++;

    // Devolvemos el id del nodo creado.
    return id;
}

// Añade un enlace entre dos nodos.
// Recibe:
//   - fromId: id del nodo origen
//   - toId: id del nodo destino
//   - cost: coste del enlace
//   - latency: latencia simulada del enlace
//
// Devuelve:
//   - true si el enlace se ha creado correctamente
//   - false si no se ha podido crear
bool Network::addLink(int fromId, int toId, int cost, int latency) {
    // No permitimos conectar un nodo consigo mismo.
    if (fromId == toId) {
        return false;
    }

    // Comprobamos que ambos nodos existen.
    // Si alguno no existe, no se crea el enlace.
    if (findNodeById(fromId) == nullptr || findNodeById(toId) == nullptr) {
        return false;
    }

    // Comprobamos que el enlace no exista ya.
    // Así evitamos duplicados como PC1-Router1 dos veces.
    if (linkExists(fromId, toId)) {
        return false;
    }

    // Creamos el enlace.
    Link newLink(fromId, toId, cost, latency);

    // Lo añadimos al vector de enlaces.
    links.push_back(newLink);

    // Indicamos que se ha creado correctamente.
    return true;
}

// Devuelve la lista de nodos.
// Se devuelve como referencia constante para no copiar el vector
// y para evitar que desde fuera se modifique directamente.
const vector<Node>& Network::getNodes() const {
    return nodes;
}

// Devuelve la lista de enlaces.
// También se devuelve como referencia constante.
const vector<Link>& Network::getLinks() const {
    return links;
}

// Busca un nodo por su id, pero solo para lectura.
// Devuelve:
//   - puntero al nodo si existe
//   - nullptr si no existe
//
// Esta versión const se usa cuando no queremos modificar la red,
// por ejemplo desde Renderer, que solo dibuja.
const Node* Network::findNodeById(int id) const {
    // Recorremos todos los nodos.
    for (const Node& node : nodes) {
        // Si encontramos el nodo con el id buscado...
        if (node.getId() == id) {
            // Devolvemos su dirección.
            return &node;
        }
    }

    // Si no se encuentra, devolvemos nullptr.
    return nullptr;
}

// Busca un nodo por su id, permitiendo modificarlo.
// Devuelve:
//   - puntero al nodo si existe
//   - nullptr si no existe
//
// Esta versión se usa para mover nodos o cambiar su estado.
Node* Network::findNodeById(int id) {
    // Recorremos todos los nodos.
    for (Node& node : nodes) {
        // Si encontramos el nodo con el id buscado...
        if (node.getId() == id) {
            // Devolvemos su dirección.
            return &node;
        }
    }

    // Si no se encuentra, devolvemos nullptr.
    return nullptr;
}

// Busca si hay un nodo en una posición concreta de la pantalla.
// Se usa para detectar si el usuario ha hecho clic encima de un nodo.
//
// Recibe:
//   - x, y: posición del ratón
//
// Devuelve:
//   - puntero al nodo si el clic cae dentro de él
//   - nullptr si no hay ningún nodo en esa posición
Node* Network::findNodeAtPosition(float x, float y) {
    // Recorremos todos los nodos.
    for (Node& node : nodes) {
        // containsPoint comprueba si el punto (x, y)
        // está dentro del círculo del nodo.
        if (node.containsPoint(x, y)) {
            return &node;
        }
    }

    // Si no hay ningún nodo en esa posición, devolvemos nullptr.
    return nullptr;
}

// Mueve un nodo a una nueva posición.
//
// Recibe:
//   - id: id del nodo que queremos mover
//   - x, y: nueva posición
//
// Devuelve:
//   - true si el nodo se ha movido
//   - false si no existe el nodo
bool Network::moveNode(int id, float x, float y) {
    // Buscamos el nodo por id.
    Node* node = findNodeById(id);

    // Si no existe, no podemos moverlo.
    if (node == nullptr) {
        return false;
    }

    // Si existe, actualizamos su posición.
    node->setPosition(x, y);

    // Indicamos que se ha movido correctamente.
    return true;
}

// Comprueba si ya existe un enlace entre dos nodos.
//
// Consideramos que los enlaces no son dirigidos.
// Es decir:
//   1 -> 2
// y
//   2 -> 1
// son el mismo enlace.
bool Network::linkExists(int fromId, int toId) const {
    // Recorremos todos los enlaces existentes.
    for (const Link& link : links) {
        // Mismo sentido: fromId -> toId
        bool sameDirection = link.getFromId() == fromId && link.getToId() == toId;

        // Sentido contrario: toId -> fromId
        bool oppositeDirection = link.getFromId() == toId && link.getToId() == fromId;

        // Si coincide en cualquiera de los dos sentidos,
        // el enlace ya existe.
        if (sameDirection || oppositeDirection) {
            return true;
        }
    }

    // Si no se ha encontrado ningún enlace igual, no existe.
    return false;
}