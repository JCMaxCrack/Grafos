// Floyd-Warshall: caminos mínimos entre todos los pares, admite pesos negativos
// y detecta ciclos negativos.
//
// Contrato común en grafos2/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Floyd-Warshall (ver Makefile). Con GRAFOS_SIN_MAIN
// definido se omite el main para poder incluirlo desde programa.cpp.

#include <limits>

#include "grafos2/algoritmos.hpp"
#ifndef GRAFOS_SIN_MAIN
#include "tests2/pruebas.hpp"
#endif

namespace grafos {

// Programación dinámica: d[i][j] con k = 0..V-1 como vértices intermedios
// permitidos. Se guarda también sig[i][j], el primer paso de la mejor ruta, para
// reconstruirla. Un ciclo negativo deja d[k][k] < 0; el par (origen, destino) está
// afectado si algún k con d[k][k] < 0 es alcanzable desde origen y llega al destino.
// Tiempo Θ(V³), memoria Θ(V²).
Resultado floyd_warshall(const Grafo& grafo, int origen, int destino) {
    grafo.validar_nodo(origen);
    grafo.validar_nodo(destino);
    constexpr double INF = std::numeric_limits<double>::infinity();
    const auto n = static_cast<std::size_t>(grafo.n_vertices());
    auto d = grafo.a_matriz();
    std::vector<std::vector<int>> sig(n, std::vector<int>(n, -1));
    for (std::size_t i = 0; i < n; ++i) {
        sig[i][i] = static_cast<int>(i);
        for (const auto& [v, peso] : grafo.vecinos(static_cast<int>(i))) {
            (void)peso;
            sig[i][static_cast<std::size_t>(v)] = v;
        }
    }

    for (std::size_t k = 0; k < n; ++k) {
        OPERACIONES += n * n;
        for (std::size_t i = 0; i < n; ++i) {
            const double dik = d[i][k];
            if (dik == INF) continue;
            for (std::size_t j = 0; j < n; ++j) {
                const double dkj = d[k][j];
                if (dkj != INF && dik + dkj < d[i][j]) {
                    d[i][j] = dik + dkj;
                    sig[i][j] = sig[i][k];
                }
            }
        }
    }

    const auto o = static_cast<std::size_t>(origen);
    const auto t = static_cast<std::size_t>(destino);
    for (std::size_t k = 0; k < n; ++k) {
        if (d[k][k] < 0 && d[o][k] != INF && d[k][t] != INF) {
            throw CicloNegativoError("un ciclo negativo impide definir la distancia origen -> destino");
        }
    }
    if (d[o][t] == INF) return {INF, {}};
    std::vector<int> ruta{origen};
    for (int u = origen; u != destino;) {
        u = sig[static_cast<std::size_t>(u)][t];
        ruta.push_back(u);
    }
    return {d[o][t], ruta};
}

}  // namespace grafos

#ifndef GRAFOS_SIN_MAIN
int main() {
    return grafos::pruebas::ejecutar("floyd_warshall", grafos::floyd_warshall);
}
#endif
