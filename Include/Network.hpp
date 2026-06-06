/*
 * Archivo: Network.hpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Declaración de la clase Network, encargada de representar la red completa
 *   del simulador. Una Network está formada por una colección de nodos y una
 *   colección de enlaces entre ellos. Esta clase centraliza las operaciones
 *   para añadir nodos, añadir enlaces, consultar la estructura de la red,
 *   buscar nodos mediante su identificador, buscar nodos por posición en
 *   pantalla y mover nodos dentro de la ventana.
 */

#ifndef NETWORK_HPP
#define NETWORK_HPP

// Incluimos vector porque guardaremos listas de nodos y enlaces.
#include <vector>

// Incluimos string porque addNode recibe nombres.
#include <string>

// Incluimos Node y Link porque Network está formada por nodos y enlaces.
#include "Node.hpp"
#include "Link.hpp"

using namespace std;

// Clase que representa la red completa.
// A nivel de EDA, esta clase es nuestro grafo:
//   nodos  -> vértices
//   links  -> aristas
class Network {
private:
    // Vector con todos los nodos de la red.
    vector<Node> nodes;

    // Vector con todos los enlaces de la red.
    vector<Link> links;

    // Siguiente identificador disponible para crear un nodo.
    int nextNodeId;

public:
    // Constructor.
    // Inicializa la red vacía.
    Network();

    // Añade un nodo a la red y devuelve el id asignado.
    int addNode(const string& name, NodeType type, float x, float y);

    // Añade un enlace entre dos nodos.
    //
    // Devuelve:
    //   true  -> si se ha creado correctamente
    //   false -> si el enlace no se puede crear
    bool addLink(int fromId, int toId, int cost, int latency);

    // Devuelve todos los nodos.
    // Se devuelve referencia constante para evitar copias y modificaciones externas.
    const vector<Node>& getNodes() const;

    // Devuelve todos los enlaces.
    // Se devuelve referencia constante para evitar copias y modificaciones externas.
    const vector<Link>& getLinks() const;

    // Busca un nodo por id en modo solo lectura.
    // Esta versión se usa desde métodos const, como los del Renderer.
    const Node* findNodeById(int id) const;

    // Busca un nodo por id permitiendo modificarlo.
    // Esta versión se usa para mover nodos.
    Node* findNodeById(int id);

    // Busca si hay un nodo en una posición concreta de la pantalla.
    // Se usa para detectar clics del ratón sobre nodos.
    Node* findNodeAtPosition(float x, float y);

    // Mueve un nodo a una nueva posición.
    bool moveNode(int id, float x, float y);

    // Comprueba si ya existe un enlace entre dos nodos.
    bool linkExists(int fromId, int toId) const;
};

#endif