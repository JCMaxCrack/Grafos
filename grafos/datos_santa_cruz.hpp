// Red vial simplificada de las 15 provincias del departamento de Santa Cruz.
//
// Es el grafo de docs/grafo_provincias_santa_cruz.png:
//
// * Nodos: capital de cada provincia (numeradas 0-14).
// * Aristas: conexión vial directa entre capitales, no dirigida.
// * Peso: distancia en kilómetros.
//
// IMPORTANTE: es una red SIMPLIFICADA, no el mapa vial completo. El esquema del
// grafo está "no a escala" y solo incluye 17 conexiones.

#pragma once

#include <stdexcept>
#include <string>
#include <vector>

#include "grafos/grafo.hpp"

namespace grafos::datos {

// Unidad de los pesos.
inline const std::string UNIDAD = "km";

// Pendiente de confirmar por el equipo: de dónde salen las distancias.
inline const std::string FUENTE = "Red simplificada del proyecto (fuente de las distancias por documentar).";

struct Nodo {
    int indice;
    std::string capital;
    std::string provincia;
};

struct AristaDato {
    int u;
    int v;
    int km;
};

// (índice, capital, provincia)
inline const std::vector<Nodo> NODOS = {
    {0, "Santa Cruz de la Sierra", "Andrés Ibáñez"},
    {1, "Warnes", "Warnes"},
    {2, "San Ignacio de Velasco", "Velasco"},
    {3, "Buena Vista", "Ichilo"},
    {4, "San José de Chiquitos", "Chiquitos"},
    {5, "Portachuelo", "Sara"},
    {6, "Lagunillas", "Cordillera"},
    {7, "Vallegrande", "Vallegrande"},
    {8, "Samaipata", "Florida"},
    {9, "Montero", "Obispo Santistevan"},
    {10, "Concepción", "Ñuflo de Chávez"},
    {11, "San Matías", "Ángel Sandoval"},
    {12, "Comarapa", "Caballero"},
    {13, "Puerto Suárez", "Germán Busch"},
    {14, "Ascensión de Guarayos", "Guarayos"},
};

// (nodo u, nodo v, kilómetros)
inline const std::vector<AristaDato> ARISTAS = {
    {0, 1, 30},
    {0, 2, 370},
    {0, 4, 266},
    {0, 5, 73},
    {0, 6, 277},
    {0, 8, 120},
    {0, 10, 290},
    {0, 14, 296},
    {1, 9, 22},
    {2, 4, 207},
    {2, 10, 171},
    {2, 11, 301},
    {3, 5, 31},
    {4, 13, 365},
    {5, 9, 19},
    {7, 8, 119},
    {8, 12, 120},
};

// Atajo con los nombres de las capitales, por índice.
inline std::vector<std::string> nombres() {
    std::vector<std::string> resultado;
    for (const auto& nodo : NODOS) {
        resultado.push_back(nodo.capital);
    }
    return resultado;
}

// Construye un grafo nuevo (no dirigido, 15 nodos, 17 aristas).
inline Grafo construir_grafo() {
    Grafo g(static_cast<int>(NODOS.size()), false, nombres());
    for (const auto& arista : ARISTAS) {
        g.agregar_arista(arista.u, arista.v, arista.km);
    }
    return g;
}

// Índice del nodo a partir del nombre exacto de su capital.
//
// Lanza std::invalid_argument si la capital no existe.
inline int indice_de(const std::string& capital) {
    for (const auto& nodo : NODOS) {
        if (nodo.capital == capital) {
            return nodo.indice;
        }
    }
    throw std::invalid_argument("capital desconocida: '" + capital + "'");
}

}  // namespace grafos::datos
