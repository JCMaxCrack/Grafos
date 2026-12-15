// Dijkstra: camino mínimo desde un origen, solo con pesos no negativos.
//
// Contrato común en grafos/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Dijkstra (ver Makefile).

#include "grafos/algoritmos.hpp"
#include "tests/pruebas.hpp"

namespace grafos {

Resultado dijkstra(const Grafo& /*grafo*/, int /*origen*/, int /*destino*/) {
    throw NoImplementadoError("Dijkstra aún no está implementado");
}

}  // namespace grafos

int main() {
    return grafos::pruebas::ejecutar("dijkstra", grafos::dijkstra);
}
