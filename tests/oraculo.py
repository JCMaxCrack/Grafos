"""Oráculo de referencia para las pruebas.

Calcula el camino mínimo por búsqueda exhaustiva de TODOS los caminos simples.
Es lento (exponencial), pero no comparte nada de lógica con Dijkstra,
Bellman-Ford ni Floyd-Warshall, así que sirve para comprobar de forma
independiente las respuestas conocidas. Solo sirve en grafos pequeños y sin
ciclos negativos alcanzables (con ellos no existe un mínimo). Admite pesos
negativos: en ese caso desactiva la poda por costo acumulado.
"""

from __future__ import annotations

import math

from grafos.grafo import Grafo


def caminos_optimos(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[list[int]]]:
    """Devuelve ``(distancia mínima, todas las rutas que la alcanzan)``.

    Sin conexión: ``(math.inf, [])``. Si ``origen == destino``: ``(0, [[origen]])``.
    """
    grafo.validar_nodo(origen)
    grafo.validar_nodo(destino)
    mejor = math.inf
    rutas: list[list[int]] = []
    ruta = [origen]
    visitado = {origen}
    # Con pesos negativos, un tramo parcial más caro aún puede terminar mejor.
    podar = not grafo.tiene_pesos_negativos()

    def explorar(u: int, acumulado: float) -> None:
        nonlocal mejor, rutas
        if podar and acumulado > mejor:
            return
        if u == destino:
            if acumulado < mejor:
                mejor, rutas = acumulado, [list(ruta)]
            else:
                rutas.append(list(ruta))
            return
        for v, peso in grafo.vecinos(u):
            if v not in visitado:
                visitado.add(v)
                ruta.append(v)
                explorar(v, acumulado + peso)
                ruta.pop()
                visitado.remove(v)

    explorar(origen, 0)
    return mejor, rutas


def longitud_ruta(grafo: Grafo, ruta: list[int]) -> float:
    """Suma de pesos de una ruta; ``ValueError`` si algún tramo no existe."""
    total = 0.0
    for u, v in zip(ruta, ruta[1:]):
        pesos = [peso for w, peso in grafo.vecinos(u) if w == v]
        if not pesos:
            raise ValueError(f"no existe la arista {u} -> {v}")
        total += pesos[0]
    return total
