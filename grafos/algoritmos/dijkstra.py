"""Dijkstra: camino mínimo desde un origen, solo con pesos no negativos."""

from ..grafo import Grafo


def dijkstra(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[int]]:
    """Camino mínimo ``origen -> destino`` con Dijkstra.

    Contrato común en ``grafos.algoritmos``. Lanza ``PesoNegativoError`` si
    el grafo tiene alguna arista negativa.

    Pendiente: se implementa en la Fase 3.
    """
    raise NotImplementedError("Dijkstra se implementa en la Fase 3")
