// Dijkstra: camino mínimo desde un origen, solo con pesos no negativos.
//
// Contrato común en grafos2/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Dijkstra (ver Makefile). Con GRAFOS_SIN_MAIN
// definido se omite el main para poder incluirlo desde programa.cpp.

#include <functional>
#include <limits>
#include <queue>

#include "grafos2/algoritmos.hpp"
#ifndef GRAFOS_SIN_MAIN
#include "tests2/pruebas.hpp"
#endif

namespace grafos {

// Cola de prioridad (montículo binario) con eliminación perezosa: se insertan
// entradas repetidas y se descartan al sacarlas si están desactualizadas.
// Se detiene al fijar el destino. Tiempo O((V + E) log V), memoria O(V + E).
Resultado dijkstra(const Grafo& grafo, int origen, int destino) {
    grafo.validar_nodo(origen);
    grafo.validar_nodo(destino);
    if (grafo.tiene_pesos_negativos()) {
        throw PesoNegativoError("Dijkstra no admite aristas de peso negativo");
    }
    constexpr double INF = std::numeric_limits<double>::infinity();
    const auto n = static_cast<std::size_t>(grafo.n_vertices());
    std::vector<double> dist(n, INF);
    std::vector<int> padre(n, -1);

    using Entrada = std::pair<double, int>;
    std::priority_queue<Entrada, std::vector<Entrada>, std::greater<Entrada>> cola;
    dist[static_cast<std::size_t>(origen)] = 0;
    cola.emplace(0.0, origen);

    while (!cola.empty()) {
        const auto [d, u] = cola.top();
        cola.pop();
        if (d > dist[static_cast<std::size_t>(u)]) continue;  // entrada vieja
        if (u == destino) break;
        for (const auto& [v, peso] : grafo.vecinos(u)) {
            ++OPERACIONES;
            if (d + peso < dist[static_cast<std::size_t>(v)]) {
                dist[static_cast<std::size_t>(v)] = d + peso;
                padre[static_cast<std::size_t>(v)] = u;
                cola.emplace(d + peso, v);
            }
        }
    }

    if (dist[static_cast<std::size_t>(destino)] == INF) return {INF, {}};
    return {dist[static_cast<std::size_t>(destino)], reconstruir_ruta(padre, origen, destino)};
}

}  // namespace grafos

#ifndef GRAFOS_SIN_MAIN
int main() {
    return grafos::pruebas::ejecutar("dijkstra", grafos::dijkstra);
}
#endif
