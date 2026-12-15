"""Bellman-Ford: camino mínimo desde un origen, admite pesos negativos."""

from ..grafo import Grafo


def bellman_ford(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[int]]:
    """Camino mínimo ``origen -> destino`` con Bellman-Ford.

    Contrato común en ``grafos.algoritmos``. Lanza ``CicloNegativoError`` si
    un ciclo negativo alcanzable desde ``origen`` impide definir la distancia
    hasta ``destino``.

    Pendiente: se implementa en la Fase 3.
    """
    raise NotImplementedError("Bellman-Ford se implementa en la Fase 3")
