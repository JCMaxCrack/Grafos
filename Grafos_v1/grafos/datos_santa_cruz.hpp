// Red vial simplificada de las 15 provincias del departamento de Santa Cruz.
//
// Es el grafo de docs/grafo_provincias_santa_cruz.png:
//
// * Nodos: capital de cada provincia (numeradas 0-14).
// * Aristas: conexión entre capitales, no dirigida.
// * Peso: kilómetros de la ruta más corta en datos_municipios.hpp (estimados).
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
inline const std::string FUENTE = "Rutas más cortas entre capitales en el grafo de municipios (distancias estimadas, no oficiales).";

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
    {0, 2, 475},
    {0, 4, 330},
    {0, 5, 71},
    {0, 6, 279},
    {0, 8, 110},
    {0, 10, 329},
    {0, 14, 333},
    {1, 9, 22},
    {2, 4, 216},
    {2, 10, 146},
    {2, 11, 341},
    {3, 5, 31},
    {4, 13, 420},
    {5, 9, 19},
    {7, 8, 78},
    {8, 12, 95},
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
