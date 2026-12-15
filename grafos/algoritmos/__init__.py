"""Algoritmos de caminos mínimos.

Los tres comparten la MISMA firma::

    algoritmo(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[int]]

Contrato común (ver ``docs/informe/informe.md``, sección de modelado):

* Devuelve ``(distancia, ruta)``. ``ruta`` es la lista de nodos desde
  ``origen`` hasta ``destino``, ambos incluidos.
* ``origen == destino``  ->  ``(0, [origen])``.
* Sin conexión           ->  ``(math.inf, [])``.
* Nodo inválido          ->  ``ValueError``.
* Dijkstra con pesos negativos        -> ``PesoNegativoError``.
* Bellman-Ford / Floyd-Warshall con un ciclo negativo que afecta al par
  origen-destino                       -> ``CicloNegativoError``.
"""

from collections.abc import Callable

from ..grafo import Grafo
from .bellman_ford import bellman_ford
from .dijkstra import dijkstra
from .floyd_warshall import floyd_warshall

#: Tipo del resultado: ``(distancia, ruta)``.
Resultado = tuple[float, list[int]]

#: Tipo de cualquier algoritmo del proyecto.
Algoritmo = Callable[[Grafo, int, int], Resultado]

#: Registro por nombre, usado por las pruebas y por el programa de consola.
ALGORITMOS: dict[str, Algoritmo] = {
    "dijkstra": dijkstra,
    "bellman_ford": bellman_ford,
    "floyd_warshall": floyd_warshall,
}

__all__ = [
    "ALGORITMOS",
    "Algoritmo",
    "Resultado",
    "bellman_ford",
    "dijkstra",
    "floyd_warshall",
]
