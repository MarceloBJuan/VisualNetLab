# VisualNetLab

**Autor:** Juan Marcelo Blasco

## Descripción

VisualNetLab es un simulador visual de redes desarrollado en **C++** utilizando la librería gráfica **SFML**.

El proyecto permite representar una topología de red mediante nodos y enlaces. Los nodos pueden ser de tipo **PC**, **Router** o **Server**, y se pueden mover, seleccionar y conectar gráficamente dentro de una ventana.

El objetivo principal del proyecto es repasar y aplicar conceptos de programación modular en C++, estructuras de datos, grafos, programación orientada a objetos, interacción gráfica e introducción a simulación de redes.

---

## Estado actual del proyecto

Versión actual: **v1.0**

Actualmente el proyecto permite:

- Abrir una ventana gráfica con SFML.
- Dibujar nodos de distintos tipos:
  - PC
  - Router
  - Server
- Dibujar enlaces entre nodos.
- Seleccionar nodos con el ratón.
- Mover nodos arrastrándolos con clic izquierdo.
- Crear nuevos nodos usando el teclado.
- Crear enlaces entre nodos usando clic derecho.
- Resaltar visualmente nodos seleccionados o marcados como inicio de enlace.
- Organizar el código en varios archivos `.hpp` y `.cpp`.

---

## Controles

| Acción | Control |
|---|---|
| Seleccionar nodo | Clic izquierdo sobre un nodo |
| Mover nodo | Mantener clic izquierdo y arrastrar |
| Crear PC | Tecla `1` |
| Crear Router | Tecla `2` |
| Crear Server | Tecla `3` |
| Elegir inicio de enlace | Clic derecho sobre un nodo |
| Crear enlace | Clic derecho sobre otro nodo |
| Cancelar selección/enlace | Tecla `Escape` |
| Cerrar ventana | Botón `X` de la ventana |

---

## Colores de los nodos

| Tipo de nodo | Color |
|---|---|
| PC | Azul |
| Router | Naranja |
| Server | Verde |

Estados visuales:

| Estado | Borde |
|---|---|
| Nodo normal | Blanco |
| Nodo seleccionado | Amarillo |
| Nodo marcado como inicio de enlace | Rojo |

---

## Estructura del proyecto

```txt
VisualNetLab/
├── include/
│   ├── Punto.hpp
│   ├── Node.hpp
│   ├── Link.hpp
│   ├── Network.hpp
│   └── Renderer.hpp
│
├── src/
│   ├── main.cpp
│   ├── Punto.cpp
│   ├── Node.cpp
│   ├── Link.cpp
│   ├── Network.cpp
│   └── Renderer.cpp
│
└── README.md
