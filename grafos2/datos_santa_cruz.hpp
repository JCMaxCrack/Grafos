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

#include "grafos2/grafo.hpp"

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
    {0, "Ascensión de Guarayos", "Guarayos"},
    {1, "Buena Vista", "Ichilo"},
    {2, "Comarapa", "Caballero"},
    {3, "Concepción", "Ñuflo de Chávez"},
    {4, "Lagunillas", "Cordillera"},
    {5, "Montero", "Obispo Santistevan"},
    {6, "Portachuelo", "Sara"},
    {7, "Puerto Suárez", "Germán Busch"},
    {8, "Samaipata", "Florida"},
    {9, "San Ignacio de Velasco", "Velasco"},
    {10, "San José de Chiquitos", "Chiquitos"},
    {11, "San Matías", "Ángel Sandoval"},
    {12, "Santa Cruz de la Sierra", "Andrés Ibáñez"},
    {13, "Vallegrande", "Vallegrande"},
    {14, "Warnes", "Warnes"},
};

// (nodo u, nodo v, kilómetros)
inline const std::vector<AristaDato> ARISTAS = {
    {0, 12, 333},
    {1, 6, 31},
    {2, 8, 95},
    {3, 9, 146},
    {3, 12, 329},
    {4, 12, 279},
    {5, 6, 19},
    {5, 14, 22},
    {6, 12, 71},
    {7, 10, 420},
    {8, 12, 110},
    {8, 13, 78},
    {9, 10, 216},
    {9, 11, 341},
    {9, 12, 475},
    {10, 12, 330},
    {12, 14, 30},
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
