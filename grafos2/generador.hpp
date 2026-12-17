// Generador de grafos sintéticos para la experimentación.
//
// Los grafos generados son datos de PRUEBA, no una red vial real, y así deben
// identificarse en el informe.

#pragma once

#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <vector>

#include "grafos2/errores.hpp"
#include "grafos2/grafo.hpp"

namespace grafos {

namespace detalle_generador {

// Generador pseudoaleatorio SplitMix64. Se usa en lugar de <random> porque sus
// distribuciones no están especificadas por el estándar: así la misma semilla da
// el mismo grafo con cualquier compilador.
struct Rng {
    std::uint64_t estado;
    std::uint64_t siguiente() {
        std::uint64_t z = (estado += 0x9E3779B97F4A7C15ULL);
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }
    // Entero uniforme en [0, m).
    std::uint64_t hasta(std::uint64_t m) { return siguiente() % m; }
    // Entero uniforme en [a, b].
    int entre(int a, int b) { return a + static_cast<int>(hasta(static_cast<std::uint64_t>(b - a) + 1)); }
};

}  // namespace detalle_generador

// Genera un grafo sintético reproducible.
//
// * n: cantidad de vértices (n >= 1).
// * densidad: fracción, entre 0 y 1, de las aristas posibles que existen
//   (E = densidad * n * (n - 1) / 2 en no dirigido; n * (n - 1) en dirigido).
//   Nunca es menor que lo necesario para que el grafo sea conexo (n - 1 aristas,
//   o 2(n - 1) arcos si es dirigido).
// * semilla: misma semilla y mismos parámetros -> mismo grafo exacto.
// * Los pesos son enteros uniformes en [peso_min, peso_max].
// * El grafo resultante es conexo (en el dirigido, fuertemente conexo): se parte
//   de un árbol generador aleatorio y luego se agregan aristas al azar.
//
// Lanza std::invalid_argument si los parámetros no son válidos.
inline Grafo generar_grafo(int n, double densidad, std::uint64_t semilla, int peso_min = 1, int peso_max = 100,
                           bool dirigido = false) {
    if (n < 1) throw std::invalid_argument("n debe ser >= 1");
    if (!(densidad >= 0.0 && densidad <= 1.0)) throw std::invalid_argument("la densidad debe estar entre 0 y 1");
    if (peso_min > peso_max) throw std::invalid_argument("peso_min no puede ser mayor que peso_max");

    detalle_generador::Rng rng{semilla};
    Grafo grafo(n, dirigido);
    const auto N = static_cast<std::uint64_t>(n);
    const std::uint64_t posibles = dirigido ? N * (N - 1) : N * (N - 1) / 2;
    const std::uint64_t del_arbol = dirigido ? 2 * (N - 1) : N - 1;
    std::uint64_t objetivo = static_cast<std::uint64_t>(std::llround(densidad * static_cast<double>(posibles)));
    if (objetivo < del_arbol) objetivo = del_arbol;
    if (objetivo > posibles) objetivo = posibles;

    std::unordered_set<std::uint64_t> usadas;
    const auto agregar = [&](int u, int v) {
        const auto a = dirigido ? u : std::min(u, v);
        const auto b = dirigido ? v : std::max(u, v);
        if (!usadas.insert(static_cast<std::uint64_t>(a) * N + static_cast<std::uint64_t>(b)).second) return false;
        grafo.agregar_arista(u, v, rng.entre(peso_min, peso_max));
        return true;
    };

    // Árbol generador: el vértice i de una permutación aleatoria se une a uno anterior.
    std::vector<int> perm(static_cast<std::size_t>(n));
    for (int i = 0; i < n; ++i) perm[static_cast<std::size_t>(i)] = i;
    for (int i = n - 1; i > 0; --i) {
        std::swap(perm[static_cast<std::size_t>(i)], perm[rng.hasta(static_cast<std::uint64_t>(i) + 1)]);
    }
    for (int i = 1; i < n; ++i) {
        const int u = perm[static_cast<std::size_t>(i)];
        const int v = perm[rng.hasta(static_cast<std::uint64_t>(i))];
        agregar(u, v);
        if (dirigido) agregar(v, u);
    }

    // Aristas adicionales al azar hasta llegar al objetivo.
    while (usadas.size() < objetivo) {
        const int u = static_cast<int>(rng.hasta(N));
        const int v = static_cast<int>(rng.hasta(N));
        if (u != v) agregar(u, v);
    }
    return grafo;
}

}  // namespace grafos
