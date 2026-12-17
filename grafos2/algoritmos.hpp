// Algoritmos de caminos mínimos.
//
// Los tres comparten la MISMA firma:
//
//     Resultado algoritmo(const Grafo& grafo, int origen, int destino);
//
// Contrato común (ver docs/informe/informe.md, sección de modelado):
//
// * Devuelve {distancia, ruta}. ruta es el vector de nodos desde origen hasta
//   destino, ambos incluidos.
// * origen == destino  ->  {0, {origen}}.
// * Sin conexión       ->  {infinito, {}}.
// * Nodo inválido      ->  std::invalid_argument.
// * Dijkstra con pesos negativos        -> PesoNegativoError.
// * Bellman-Ford / Floyd-Warshall con un ciclo negativo que afecta al par
//   origen-destino                      -> CicloNegativoError.
//
// Cada algoritmo se define en su propio archivo:
// grafos2/algoritmos/dijkstra.cpp, bellman_ford.cpp y floyd_warshall.cpp.

#pragma once

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include "grafos2/errores.hpp"
#include "grafos2/grafo.hpp"

namespace grafos {

// Tipo del resultado: {distancia, ruta}.
using Resultado = std::pair<double, std::vector<int>>;

// Contador de operaciones elementales (intentos de relajación de una arista, o
// iteraciones del bucle interno de Floyd-Warshall). Lo usa el experimento para
// medir el costo sin depender del reloj. Quien lo use lo pone en 0 antes de llamar.
inline unsigned long long OPERACIONES = 0;

// Reconstruye la ruta origen -> destino siguiendo los padres desde el destino.
inline std::vector<int> reconstruir_ruta(const std::vector<int>& padre, int origen, int destino) {
    std::vector<int> ruta;
    for (int v = destino; v != -1; v = padre[static_cast<std::size_t>(v)]) {
        ruta.push_back(v);
        if (v == origen) break;
    }
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}

// Tipo de cualquier algoritmo del proyecto.
using Algoritmo = Resultado (*)(const Grafo&, int, int);

// Camino mínimo origen -> destino con Dijkstra.
//
// Lanza PesoNegativoError si el grafo tiene alguna arista negativa.
Resultado dijkstra(const Grafo& grafo, int origen, int destino);

// Camino mínimo origen -> destino con Bellman-Ford.
//
// Lanza CicloNegativoError si un ciclo negativo alcanzable desde origen impide
// definir la distancia hasta destino.
Resultado bellman_ford(const Grafo& grafo, int origen, int destino);

// Camino mínimo origen -> destino con Floyd-Warshall.
//
// Calcula las distancias de todos los pares y devuelve la del par pedido, para
// respetar la misma firma que los demás algoritmos. Lanza CicloNegativoError si
// un ciclo negativo impide definir la distancia origen -> destino.
Resultado floyd_warshall(const Grafo& grafo, int origen, int destino);

// Nombres de los tres algoritmos, usados por las pruebas y por el programa de consola.
inline const std::vector<std::string> NOMBRES_ALGORITMOS = {"dijkstra", "bellman_ford", "floyd_warshall"};

}  // namespace grafos
