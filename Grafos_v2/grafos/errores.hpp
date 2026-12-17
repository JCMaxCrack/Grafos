// Excepciones del proyecto.
//
// Definen los casos límite en los que un algoritmo de caminos mínimos no puede
// entregar una respuesta válida. Las dos primeras heredan de
// std::invalid_argument para poder capturarlas de forma genérica en el
// programa de consola.

#pragma once

#include <stdexcept>
#include <string>

namespace grafos {

// Dijkstra recibió un grafo con al menos una arista de peso negativo.
//
// Dijkstra solo es correcto con pesos no negativos, por eso se rechaza la
// entrada en lugar de devolver un resultado posiblemente erróneo.
class PesoNegativoError : public std::invalid_argument {
public:
    explicit PesoNegativoError(const std::string& mensaje) : std::invalid_argument(mensaje) {}
};

// La distancia origen -> destino no está definida por un ciclo negativo.
//
// Ocurre cuando existe un ciclo de peso total negativo que se puede recorrer
// en algún camino del origen al destino: cada vuelta reduce la distancia y no
// existe un mínimo. Lo lanzan Bellman-Ford y Floyd-Warshall.
class CicloNegativoError : public std::invalid_argument {
public:
    explicit CicloNegativoError(const std::string& mensaje) : std::invalid_argument(mensaje) {}
};

// La función existe con su firma final, pero todavía no está implementada.
class NoImplementadoError : public std::logic_error {
public:
    explicit NoImplementadoError(const std::string& mensaje) : std::logic_error(mensaje) {}
};

}  // namespace grafos
