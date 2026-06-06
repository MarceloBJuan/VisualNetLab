/*
 * Archivo: Renderer.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Implementación de la clase Renderer. Este fichero contiene las funciones
 *   encargadas de dibujar la red en la ventana principal del programa. Primero
 *   se dibujan los enlaces entre nodos y después los nodos, para que estos
 *   queden visibles por encima de las líneas. También se asigna un color
 *   distinto a cada tipo de nodo: PC, router o servidor. Los nodos seleccionados
 *   o usados como inicio de enlace se resaltan con un borde especial.
 */

#include "../include/Renderer.hpp"
#include <cmath>

using namespace std;
using namespace sf;

// Dibuja la red completa.
// Primero dibuja los enlaces y luego los nodos.
//
// Recibe:
//   - window: ventana donde se dibuja
//   - network: red que queremos representar
//   - selectedNodeId: id del nodo seleccionado con clic izquierdo
//   - linkStartNodeId: id del nodo marcado como inicio de enlace con clic derecho
void Renderer::drawNetwork(RenderWindow& window, const Network& network, int selectedNodeId, int linkStartNodeId) const {
    // Dibujamos primero las líneas de conexión.
    drawLinks(window, network);

    // Después dibujamos los nodos encima de las líneas.
    drawNodes(window, network, selectedNodeId, linkStartNodeId);
}

// Dibuja todos los enlaces de la red.
// Cada enlace se representa como una línea blanca entre dos nodos.
void Renderer::drawLinks(RenderWindow& window, const Network& network) const {
    // Recorremos todos los enlaces de la red.
    for (const Link& link : network.getLinks()) {
        // Cada enlace guarda ids, no nodos completos.
        // Por eso buscamos el nodo origen y el nodo destino usando sus ids.
        const Node* from = network.findNodeById(link.getFromId());
        const Node* to = network.findNodeById(link.getToId());

        // Solo dibujamos el enlace si los dos nodos existen.
        if (from != nullptr && to != nullptr) {
            // Obtenemos la posición del nodo origen.
            Punto fromPos = from->getPosition();

            // Obtenemos la posición del nodo destino.
            Punto toPos = to->getPosition();

            // Coordenadas del punto inicial de la línea.
            float x1 = fromPos.getX();
            float y1 = fromPos.getY();

            // Coordenadas del punto final de la línea.
            float x2 = toPos.getX();
            float y2 = toPos.getY();

            // Diferencia horizontal entre los dos nodos.
            float dx = x2 - x1;

            // Diferencia vertical entre los dos nodos.
            float dy = y2 - y1;

            // Longitud de la línea usando el teorema de Pitágoras.
            float length = sqrt(dx * dx + dy * dy);

            // Ángulo que debe tener la línea para apuntar al segundo nodo.
            // atan2 devuelve el ángulo en radianes.
            // Multiplicamos por 180/pi para convertirlo a grados.
            float angle = atan2(dy, dx) * 180 / 3.14159265;

            // Creamos un rectángulo que hará de línea.
            // length es el largo.
            // 4 es el grosor.
            RectangleShape line(Vector2f(length, 4));

            // Colocamos la línea en el centro del nodo origen.
            line.setPosition(Vector2f(x1, y1));

            // Giramos la línea para que apunte hacia el nodo destino.
            line.setRotation(degrees(angle));

            // Ponemos la línea de color blanco.
            line.setFillColor(Color::White);

            // Dibujamos la línea en la ventana.
            window.draw(line);
        }
    }
}

// Dibuja todos los nodos de la red.
// Cada nodo se representa como un círculo de color.
void Renderer::drawNodes(RenderWindow& window, const Network& network, int selectedNodeId, int linkStartNodeId) const {
    // Recorremos todos los nodos de la red.
    for (const Node& node : network.getNodes()) {
        // Obtenemos el radio del nodo.
        float radius = node.getRadius();

        // Obtenemos la posición del nodo.
        Punto position = node.getPosition();

        // Creamos un círculo de SFML con el radio del nodo.
        CircleShape circle(radius);

        // Cambiamos el origen del círculo.
        // Por defecto, SFML coloca los objetos usando la esquina superior izquierda.
        // Nosotros queremos que la posición del nodo sea el centro del círculo.
        circle.setOrigin(Vector2f(radius, radius));

        // Colocamos el círculo en la posición del nodo.
        // Convertimos nuestro Punto a Vector2f, que es lo que usa SFML.
        circle.setPosition(Vector2f(position.getX(), position.getY()));

        // Asignamos el color interno según el tipo de nodo.
        circle.setFillColor(getNodeColor(node.getType()));

        // Si el nodo es el inicio de un enlace, lo marcamos en rojo.
        if (node.getId() == linkStartNodeId) {
            circle.setOutlineColor(Color::Red);
            circle.setOutlineThickness(6);
        }

        // Si el nodo está seleccionado, lo marcamos en amarillo.
        else if (node.getId() == selectedNodeId) {
            circle.setOutlineColor(Color::Yellow);
            circle.setOutlineThickness(5);
        }

        // Si no tiene ningún estado especial, borde blanco normal.
        else {
            circle.setOutlineColor(Color::White);
            circle.setOutlineThickness(3);
        }

        // Dibujamos el círculo en la ventana.
        window.draw(circle);
    }
}

// Devuelve el color correspondiente a cada tipo de nodo.
//
// PC      -> azul
// Router  -> naranja
// Server  -> verde
Color Renderer::getNodeColor(NodeType type) const {
    switch (type) {
        case PC:
            return Color(80, 160, 255);

        case Router:
            return Color(255, 190, 80);

        case Server:
            return Color(100, 220, 120);

        default:
            return Color::White;
    }
}