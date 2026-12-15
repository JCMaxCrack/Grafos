"""Casos con respuesta conocida.

Hay dos bloques:

1. ``test_caso_es_correcto``: comprueba que la tabla de respuestas esperadas es
   correcta, contrastándola con el oráculo de fuerza bruta. Pasa desde la Fase 2.
2. ``test_algoritmo_resuelve_caso``: ejecuta cada algoritmo contra cada caso.
   Marcado como fallo esperado (``xfail`` estricto) mientras los algoritmos sean
   esqueletos. En la Fase 3, al implementarlos, el ``xfail`` estricto avisa
   (XPASS) y la marca se elimina.
"""

from __future__ import annotations

import math

import pytest

from grafos.algoritmos import ALGORITMOS
from tests.casos_conocidos import CASOS
from tests.oraculo import caminos_optimos, longitud_ruta

IDS = [caso.nombre for caso in CASOS]


def test_nombres_de_casos_son_unicos() -> None:
    assert len(set(IDS)) == len(IDS)


@pytest.mark.parametrize("caso", CASOS, ids=IDS)
def test_caso_es_correcto(caso) -> None:
    """La respuesta esperada coincide con la búsqueda exhaustiva independiente."""
    grafo = caso.construir()
    grafo.validar_nodo(caso.origen)
    grafo.validar_nodo(caso.destino)

    if caso.distancia is None:
        # Sin distancia definida: debe existir un error esperado para los 3.
        assert caso.ruta is None
        assert set(caso.errores) == set(ALGORITMOS)
        return

    mejor, rutas = caminos_optimos(grafo, caso.origen, caso.destino)
    assert mejor == caso.distancia
    assert len(rutas) <= 1, "empate entre rutas óptimas: la ruta esperada no sería única"
    assert tuple(rutas[0] if rutas else ()) == caso.ruta

    if caso.ruta:
        assert caso.ruta[0] == caso.origen and caso.ruta[-1] == caso.destino
        assert longitud_ruta(grafo, list(caso.ruta)) == caso.distancia
    else:
        assert math.isinf(caso.distancia)


@pytest.mark.parametrize("caso", CASOS, ids=IDS)
def test_errores_esperados_son_de_algoritmos_existentes(caso) -> None:
    assert set(caso.errores) <= set(ALGORITMOS)


@pytest.mark.xfail(
    raises=NotImplementedError,
    strict=True,
    reason="Fase 3: los algoritmos aún son esqueletos",
)
@pytest.mark.parametrize("caso", CASOS, ids=IDS)
@pytest.mark.parametrize("nombre_algoritmo", sorted(ALGORITMOS))
def test_algoritmo_resuelve_caso(nombre_algoritmo: str, caso) -> None:
    algoritmo = ALGORITMOS[nombre_algoritmo]
    grafo = caso.construir()

    if nombre_algoritmo in caso.errores:
        with pytest.raises(caso.errores[nombre_algoritmo]):
            algoritmo(grafo, caso.origen, caso.destino)
        return

    distancia, ruta = algoritmo(grafo, caso.origen, caso.destino)
    assert distancia == caso.distancia
    assert tuple(ruta) == caso.ruta
