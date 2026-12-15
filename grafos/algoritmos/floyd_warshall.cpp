// Floyd-Warshall: caminos mínimos entre todos los pares de nodos.
//
// Contrato común en grafos/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Floyd-Warshall (ver Makefile).

#include "grafos/algoritmos.hpp"
#include "tests/pruebas.hpp"

namespace grafos {

Resultado floyd_warshall(const Grafo& /*grafo*/, int /*origen*/, int /*destino*/) {
    throw NoImplementadoError("Floyd-Warshall aún no está implementado");
}

}  // namespace grafos

int main() {
    return grafos::pruebas::ejecutar("floyd_warshall", grafos::floyd_warshall);
}
