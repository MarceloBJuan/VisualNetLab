/*
 * Archivo: main.cpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Punto de entrada principal del programa VisualNetLab. Este fichero crea la
 *   ventana gráfica mediante SFML, inicializa una red de prueba con varios nodos
 *   y enlaces, y ejecuta el bucle principal de la aplicación. En esta versión
 *   se permite seleccionar y mover nodos con el ratón, crear nodos con el
 *   teclado y crear enlaces entre nodos usando el botón derecho del ratón.
 */

#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
#include "../include/Network.hpp"
#include "../include/Renderer.hpp"

using namespace std;
using namespace sf;

int main() {
    // Creamos la ventana principal del programa.
    // Tendrá 900 píxeles de ancho y 600 píxeles de alto.
    RenderWindow window(VideoMode({900, 600}), "VisualNetLab");

    // Creamos la red lógica.
    // Aquí se guardan los nodos y enlaces.
    Network network;

    // Creamos el objeto encargado de dibujar la red.
    Renderer renderer;

    // Contadores para poner nombres automáticos a los nodos nuevos.
    // Ejemplo: PC1, PC2, PC3...
    int pcCounter = 1;
    int routerCounter = 1;
    int serverCounter = 1;

    // Creamos tres nodos iniciales para que el programa no empiece vacío.
    // addNode devuelve el identificador del nodo creado.
    int pc1 = network.addNode("PC1", PC, 150, 300);
    int router1 = network.addNode("Router1", Router, 450, 300);
    int server1 = network.addNode("Server1", Server, 750, 300);

    // Como ya hemos creado PC1, Router1 y Server1,
    // aumentamos los contadores para que los siguientes sean PC2, Router2 y Server2.
    pcCounter++;
    routerCounter++;
    serverCounter++;

    // Creamos los enlaces iniciales:
    // PC1 ---- Router1
    // Router1 ---- Server1
    network.addLink(pc1, router1, 1, 10);
    network.addLink(router1, server1, 1, 10);

    // Guarda el id del nodo seleccionado con clic izquierdo.
    // Si vale -1, significa que no hay ningún nodo seleccionado.
    int selectedNodeId = -1;

    // Guarda el id del primer nodo elegido para crear un enlace.
    // Se usa con clic derecho.
    // Si vale -1, significa que no se está creando ningún enlace.
    int linkStartNodeId = -1;

    // Indica si estamos arrastrando un nodo con el ratón.
    bool dragging = false;

    // Bucle principal.
    // Mientras la ventana esté abierta, el programa sigue funcionando.
    while (window.isOpen()) {

        // Bucle de eventos.
        // Aquí se procesan cosas como cerrar ventana, clics, movimiento de ratón o teclas.
        while (const optional event = window.pollEvent()) {

            // Si el usuario pulsa la X de la ventana, cerramos la ventana.
            if (event->is<Event::Closed>()) {
                window.close();
            }

            // Si se ha pulsado algún botón del ratón...
            if (const auto* mousePressed = event->getIf<Event::MouseButtonPressed>()) {

                // Guardamos la posición del ratón en el momento del clic.
                float mouseX = mousePressed->position.x;
                float mouseY = mousePressed->position.y;

                // Si el botón pulsado es el izquierdo...
                if (mousePressed->button == Mouse::Button::Left) {

                    // Buscamos si en esa posición hay algún nodo.
                    Node* clickedNode = network.findNodeAtPosition(mouseX, mouseY);

                    // Si se ha pulsado encima de un nodo...
                    if (clickedNode != nullptr) {
                        // Guardamos ese nodo como seleccionado.
                        selectedNodeId = clickedNode->getId();

                        // Activamos el arrastre.
                        dragging = true;
                    } else {
                        // Si no se ha pulsado ningún nodo, quitamos la selección.
                        selectedNodeId = -1;

                        // Y nos aseguramos de que no estamos arrastrando.
                        dragging = false;
                    }
                }

                // Si el botón pulsado es el derecho...
                if (mousePressed->button == Mouse::Button::Right) {

                    // Buscamos si el clic derecho ha sido sobre un nodo.
                    Node* clickedNode = network.findNodeAtPosition(mouseX, mouseY);

                    // Si el clic derecho fue sobre un nodo...
                    if (clickedNode != nullptr) {

                        // Si todavía no habíamos elegido nodo inicial para el enlace...
                        if (linkStartNodeId == -1) {
                            // Este nodo pasa a ser el inicio del enlace.
                            linkStartNodeId = clickedNode->getId();
                        } else {
                            // Si ya había nodo inicial, este será el nodo final.
                            int linkEndNodeId = clickedNode->getId();

                            // Creamos el enlace entre ambos nodos.
                            network.addLink(linkStartNodeId, linkEndNodeId, 1, 10);

                            // Reiniciamos el modo de creación de enlace.
                            linkStartNodeId = -1;
                        }
                    } else {
                        // Si hacemos clic derecho fuera de un nodo,
                        // cancelamos la creación de enlace.
                        linkStartNodeId = -1;
                    }
                }
            }

            // Si se ha soltado algún botón del ratón...
            if (const auto* mouseReleased = event->getIf<Event::MouseButtonReleased>()) {

                // Si se ha soltado el botón izquierdo...
                if (mouseReleased->button == Mouse::Button::Left) {
                    // Dejamos de arrastrar el nodo.
                    dragging = false;
                }
            }

            // Si el ratón se ha movido...
            if (const auto* mouseMoved = event->getIf<Event::MouseMoved>()) {

                // Si estamos arrastrando y hay un nodo seleccionado...
                if (dragging && selectedNodeId != -1) {

                    // Obtenemos la nueva posición del ratón.
                    float mouseX = mouseMoved->position.x;
                    float mouseY = mouseMoved->position.y;

                    // Movemos el nodo seleccionado a esa posición.
                    network.moveNode(selectedNodeId, mouseX, mouseY);
                }
            }

            // Si se ha pulsado una tecla...
            if (const auto* keyPressed = event->getIf<Event::KeyPressed>()) {

                // Obtenemos la posición actual del ratón dentro de la ventana.
                // Los nodos nuevos aparecerán donde esté el ratón.
                Vector2i mousePosition = Mouse::getPosition(window);

                float x = mousePosition.x;
                float y = mousePosition.y;

                // Tecla 1: crear un PC.
                if (keyPressed->code == Keyboard::Key::Num1) {
                    string name = "PC" + to_string(pcCounter);
                    network.addNode(name, PC, x, y);
                    pcCounter++;
                }

                // Tecla 2: crear un Router.
                if (keyPressed->code == Keyboard::Key::Num2) {
                    string name = "Router" + to_string(routerCounter);
                    network.addNode(name, Router, x, y);
                    routerCounter++;
                }

                // Tecla 3: crear un Server.
                if (keyPressed->code == Keyboard::Key::Num3) {
                    string name = "Server" + to_string(serverCounter);
                    network.addNode(name, Server, x, y);
                    serverCounter++;
                }

                // Tecla Escape: cancelar selección, arrastre y creación de enlaces.
                if (keyPressed->code == Keyboard::Key::Escape) {
                    selectedNodeId = -1;
                    linkStartNodeId = -1;
                    dragging = false;
                }
            }
        }

        // Limpiamos la ventana con un color oscuro.
        window.clear(Color(20, 20, 25));

        // Dibujamos la red.
        // También le pasamos qué nodo está seleccionado
        // y qué nodo está marcado como inicio de enlace.
        renderer.drawNetwork(window, network, selectedNodeId, linkStartNodeId);

        // Mostramos en pantalla todo lo que se ha dibujado.
        window.display();
    }

    return 0;
}