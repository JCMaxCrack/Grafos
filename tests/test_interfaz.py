"""Criterio de salida de la Fase 2: los 3 algoritmos comparten la misma firma."""

from __future__ import annotations

import inspect

import pytest

from grafos import Grafo
from grafos.algoritmos import ALGORITMOS, bellman_ford, dijkstra, floyd_warshall
from grafos.datos_santa_cruz import construir_grafo

FIRMA_ESPERADA = ["grafo", "origen", "destino"]


def test_los_tres_algoritmos_estan_registrados() -> None:
    assert set(ALGORITMOS) == {"dijkstra", "bellman_ford", "floyd_warshall"}
    assert ALGORITMOS["dijkstra"] is dijkstra
    assert ALGORITMOS["bellman_ford"] is bellman_ford
    assert ALGORITMOS["floyd_warshall"] is floyd_warshall


@pytest.mark.parametrize("nombre", sorted(ALGORITMOS))
def test_parametros_de_la_firma(nombre: str) -> None:
    parametros = list(inspect.signature(ALGORITMOS[nombre]).parameters)
    assert parametros == FIRMA_ESPERADA


def test_firmas_idénticas_entre_algoritmos() -> None:
    firmas = {inspect.signature(f) for f in ALGORITMOS.values()}
    assert len(firmas) == 1


@pytest.mark.parametrize("nombre", sorted(ALGORITMOS))
def test_se_puede_llamar_con_el_grafo_real(nombre: str) -> None:
    """Se puede llamar con (grafo, origen, destino).

    En la Fase 2 el esqueleto lanza NotImplementedError; desde la Fase 3 debe
    devolver ``(distancia, ruta)``. Ambos estados son válidos para este test.
    """
    grafo = construir_grafo()
    assert isinstance(grafo, Grafo)
    try:
        resultado = ALGORITMOS[nombre](grafo, 0, 9)
    except NotImplementedError:
        return
    distancia, ruta = resultado
    assert isinstance(ruta, list)
    assert distancia == 52
