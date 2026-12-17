// Oráculo de referencia para las pruebas.
//
// Calcula el camino mínimo por búsqueda exhaustiva de TODOS los caminos simples.
// Es lento (exponencial), pero no comparte nada de lógica con Dijkstra,
// Bellman-Ford ni Floyd-Warshall, así que sirve para comprobar de forma
// independiente las respuestas conocidas. Solo sirve en grafos pequeños y sin
// ciclos negativos alcanzables (con ellos no existe un mínimo). Admite pesos
// negativos: en ese caso desactiva la poda por costo acumulado.

#pragma once

#include <functional>
#include <limits>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "grafos2/grafo.hpp"

namespace grafos::pruebas {

// Devuelve {distancia mínima, todas las rutas que la alcanzan}.
//
// Sin conexión: {infinito, {}}. Si origen == destino: {0, {{origen}}}.
inline std::pair<double, std::vector<std::vector<int>>> caminos_optimos(const Grafo& grafo, int origen, int destino) {
    grafo.validar_nodo(origen);
    grafo.validar_nodo(destino);
    double mejor = std::numeric_limits<double>::infinity();
    std::vector<std::vector<int>> rutas;
    std::vector<int> ruta = {origen};
    std::vector<bool> visitado(static_cast<std::size_t>(grafo.n_vertices()), false);
    visitado[static_cast<std::size_t>(origen)] = true;
    // Con pesos negativos, un tramo parcial más caro aún puede terminar mejor.
    const bool podar = !grafo.tiene_pesos_negativos();

    std::function<void(int, double)> explorar = [&](int u, double acumulado) {
        if (podar && acumulado > mejor) {
            return;
        }
        if (u == destino) {
            if (acumulado < mejor) {
                mejor = acumulado;
                rutas = {ruta};
            } else {
                rutas.push_back(ruta);
            }
            return;
        }
        for (const auto& [v, peso] : grafo.vecinos(u)) {
            if (!visitado[static_cast<std::size_t>(v)]) {
                visitado[static_cast<std::size_t>(v)] = true;
                ruta.push_back(v);
                explorar(v, acumulado + peso);
                ruta.pop_back();
                visitado[static_cast<std::size_t>(v)] = false;
            }
        }
    };

    explorar(origen, 0);
    return {mejor, rutas};
}

// Suma de pesos de una ruta; std::invalid_argument si algún tramo no existe.
inline double longitud_ruta(const Grafo& grafo, const std::vector<int>& ruta) {
    double total = 0.0;
    for (std::size_t i = 0; i + 1 < ruta.size(); ++i) {
        const int u = ruta[i];
        const int v = ruta[i + 1];
        bool encontrada = false;
        for (const auto& [w, peso] : grafo.vecinos(u)) {
            if (w == v) {
                total += peso;
                encontrada = true;
                break;
            }
        }
        if (!encontrada) {
            throw std::invalid_argument("no existe la arista " + std::to_string(u) + " -> " + std::to_string(v));
        }
    }
    return total;
}

}  // namespace grafos::pruebas
