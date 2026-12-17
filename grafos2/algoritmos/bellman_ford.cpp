// Bellman-Ford: camino mínimo desde un origen, admite pesos negativos y
// detecta ciclos negativos.
//
// Contrato común en grafos2/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Bellman-Ford (ver Makefile). Con GRAFOS_SIN_MAIN
// definido se omite el main para poder incluirlo desde programa.cpp.

#include <limits>
#include <queue>

#include "grafos2/algoritmos.hpp"
#ifndef GRAFOS_SIN_MAIN
#include "tests2/pruebas.hpp"
#endif

namespace grafos {

// Hasta V-1 pasadas relajando todas las aristas (se corta antes si una pasada
// no cambia nada). Si tras V-1 pasadas aún hay mejoras, existe un ciclo negativo
// alcanzable desde el origen: se marcan los vértices que aún mejoran y todo lo
// alcanzable desde ellos; si el destino queda marcado, su distancia no está definida.
// Tiempo O(V·E) en el peor caso, Ω(E) en el mejor; memoria O(V) adicional
// (más la copia de la lista de aristas).
Resultado bellman_ford(const Grafo& grafo, int origen, int destino) {
    grafo.validar_nodo(origen);
    grafo.validar_nodo(destino);
    constexpr double INF = std::numeric_limits<double>::infinity();
    const int n = grafo.n_vertices();
    const auto aristas = grafo.aristas();
    std::vector<double> dist(static_cast<std::size_t>(n), INF);
    std::vector<int> padre(static_cast<std::size_t>(n), -1);
    dist[static_cast<std::size_t>(origen)] = 0;

    // Intenta mejorar v pasando por u. Devuelve true si mejoró.
    const auto relajar = [&](int u, int v, double peso) {
        ++OPERACIONES;
        const double du = dist[static_cast<std::size_t>(u)];
        if (du != INF && du + peso < dist[static_cast<std::size_t>(v)]) {
            dist[static_cast<std::size_t>(v)] = du + peso;
            padre[static_cast<std::size_t>(v)] = u;
            return true;
        }
        return false;
    };
    const auto pasada = [&](std::vector<char>* mejorados) {
        bool cambio = false;
        for (const auto& [u, v, peso] : aristas) {
            if (relajar(u, v, peso)) {
                cambio = true;
                if (mejorados) (*mejorados)[static_cast<std::size_t>(v)] = 1;
            }
            if (!grafo.dirigido() && relajar(v, u, peso)) {
                cambio = true;
                if (mejorados) (*mejorados)[static_cast<std::size_t>(u)] = 1;
            }
        }
        return cambio;
    };

    bool cambio = true;
    for (int i = 0; i < n - 1 && cambio; ++i) cambio = pasada(nullptr);

    if (cambio) {  // la pasada V sigue mejorando: hay ciclo negativo
        std::vector<char> afectado(static_cast<std::size_t>(n), 0);
        pasada(&afectado);
        std::queue<int> cola;
        for (int v = 0; v < n; ++v) {
            if (afectado[static_cast<std::size_t>(v)]) cola.push(v);
        }
        while (!cola.empty()) {
            const int u = cola.front();
            cola.pop();
            for (const auto& [v, peso] : grafo.vecinos(u)) {
                (void)peso;
                if (!afectado[static_cast<std::size_t>(v)]) {
                    afectado[static_cast<std::size_t>(v)] = 1;
                    cola.push(v);
                }
            }
        }
        if (afectado[static_cast<std::size_t>(destino)]) {
            throw CicloNegativoError("un ciclo negativo impide definir la distancia origen -> destino");
        }
    }

    if (dist[static_cast<std::size_t>(destino)] == INF) return {INF, {}};
    return {dist[static_cast<std::size_t>(destino)], reconstruir_ruta(padre, origen, destino)};
}

}  // namespace grafos

#ifndef GRAFOS_SIN_MAIN
int main() {
    return grafos::pruebas::ejecutar("bellman_ford", grafos::bellman_ford);
}
#endif
