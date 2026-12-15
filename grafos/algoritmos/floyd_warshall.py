"""Floyd-Warshall: caminos mínimos entre todos los pares de nodos."""

from ..grafo import Grafo


def floyd_warshall(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[int]]:
    """Camino mínimo ``origen -> destino`` con Floyd-Warshall.

    Calcula las distancias de todos los pares y devuelve la del par pedido,
    para respetar la misma firma que los demás algoritmos. Contrato común en
    ``grafos.algoritmos``. Lanza ``CicloNegativoError`` si un ciclo negativo
    impide definir la distancia ``origen -> destino``.

    Pendiente: se implementa en la Fase 3.
    """
    raise NotImplementedError("Floyd-Warshall se implementa en la Fase 3")
