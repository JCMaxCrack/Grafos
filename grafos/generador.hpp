// Generador de grafos sintéticos para la experimentación.
//
// Los grafos generados son datos de PRUEBA, no una red vial real, y así deben
// identificarse en el informe.

#pragma once

#include <cstdint>

#include "grafos/errores.hpp"
#include "grafos/grafo.hpp"

namespace grafos {

// Genera un grafo sintético reproducible.
//
// Contrato provisional, que se cierra junto con el protocolo del experimento:
//
// * n: cantidad de vértices (por ejemplo 100, 500, 1000, 5000).
// * densidad: fracción, entre 0 y 1, de las aristas posibles que existen
//   (E = densidad * n * (n - 1) / 2 en no dirigido).
// * semilla: misma semilla y mismos parámetros -> mismo grafo exacto.
// * Los pesos son enteros uniformes en [peso_min, peso_max].
// * El grafo resultante es conexo, para que cualquier par origen-destino
//   tenga respuesta.
//
// Por ahora es un esqueleto: lanza NoImplementadoError.
inline Grafo generar_grafo([[maybe_unused]] int n, [[maybe_unused]] double densidad,
                           [[maybe_unused]] std::uint64_t semilla, [[maybe_unused]] int peso_min = 1,
                           [[maybe_unused]] int peso_max = 100, [[maybe_unused]] bool dirigido = false) {
    throw NoImplementadoError("El generador aún no está implementado");
}

}  // namespace grafos
