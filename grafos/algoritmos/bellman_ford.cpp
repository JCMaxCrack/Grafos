// Bellman-Ford: camino mínimo desde un origen, admite pesos negativos.
//
// Contrato común en grafos/algoritmos.hpp. Este archivo también genera el
// ejecutable de pruebas de Bellman-Ford (ver Makefile).

#include "grafos/algoritmos.hpp"
#include "tests/pruebas.hpp"

namespace grafos {

Resultado bellman_ford(const Grafo& /*grafo*/, int /*origen*/, int /*destino*/) {
    throw NoImplementadoError("Bellman-Ford aún no está implementado");
}

}  // namespace grafos

int main() {
    return grafos::pruebas::ejecutar("bellman_ford", grafos::bellman_ford);
}
