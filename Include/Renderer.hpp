/*
 * Archivo: Renderer.hpp
 * Autor: Juan Marcelo Blasco
 * Descripción:
 *   Declaración de la clase Renderer, responsable de dibujar gráficamente la
 *   red utilizando la librería SFML. Esta clase recibe una Network y la
 *   representa en pantalla dibujando primero los enlaces y después los nodos.
 *   Además, permite resaltar visualmente un nodo seleccionado.
 */

#ifndef RENDERER_HPP
#define RENDERER_HPP

// Incluimos SFML porque Renderer necesita usar clases gráficas como:
// RenderWindow, Color, CircleShape, RectangleShape, etc.
#include <SFML/Graphics.hpp>

// Incluimos Network porque Renderer necesita recibir una red
// para poder dibujar sus nodos y enlaces.
#include "Network.hpp"

using namespace std;
using namespace sf;

// Clase encargada exclusivamente de dibujar la red en pantalla.
// No crea nodos, no borra nodos y no modifica la red.
// Solo recibe la información y la representa visualmente.
class Renderer {
public:
    // Dibuja la red completa.
    //
    // Parámetros:
    //   window          -> ventana donde se va a dibujar
    //   network         -> red que se quiere representar
    //   selectedNodeId  -> id del nodo seleccionado con clic izquierdo
    //   linkStartNodeId -> id del nodo marcado como inicio de enlace
    //
    // Es pública porque main.cpp necesita llamarla para dibujar la red.
    void drawNetwork(RenderWindow& window, const Network& network, int selectedNodeId, int linkStartNodeId) const;

private:
    // Dibuja todos los enlaces de la red.
    // Es privada porque solo la usa internamente drawNetwork.
    void drawLinks(RenderWindow& window, const Network& network) const;

    // Dibuja todos los nodos de la red.
    // También recibe los ids especiales para pintar bordes distintos.
    void drawNodes(RenderWindow& window, const Network& network, int selectedNodeId, int linkStartNodeId) const;

    // Devuelve el color correspondiente según el tipo de nodo:
    // PC, Router o Server.
    Color getNodeColor(NodeType type) const;
};

#endif