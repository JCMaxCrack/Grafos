"""La red de datos coincide con el grafo del proyecto (docs/grafo_provincias_santa_cruz.png)."""

from __future__ import annotations

from collections import deque

from grafos.datos_santa_cruz import ARISTAS, NODOS, NOMBRES, construir_grafo, indice_de

import pytest


def test_tamano_del_grafo() -> None:
    g = construir_grafo()
    assert (g.n_vertices, g.n_aristas) == (15, 17)
    assert not g.dirigido


def test_indices_consecutivos_y_nombres_unicos() -> None:
    assert [i for i, _, _ in NODOS] == list(range(15))
    assert len(set(NOMBRES)) == 15
    assert len({provincia for _, _, provincia in NODOS}) == 15


def test_pesos_positivos() -> None:
    assert all(km > 0 for _, _, km in ARISTAS)
    assert not construir_grafo().tiene_pesos_negativos()


def test_es_conexo() -> None:
    g = construir_grafo()
    visto = {0}
    cola = deque([0])
    while cola:
        u = cola.popleft()
        for v, _ in g.vecinos(u):
            if v not in visto:
                visto.add(v)
                cola.append(v)
    assert len(visto) == 15


def test_aristas_del_grafo_de_la_fase_1() -> None:
    """Cada arista rotulada en la figura, con su distancia."""
    esperado = {
        ("Santa Cruz de la Sierra", "Warnes"): 30,
        ("Santa Cruz de la Sierra", "Portachuelo"): 73,
        ("Santa Cruz de la Sierra", "Ascensión de Guarayos"): 296,
        ("Santa Cruz de la Sierra", "Concepción"): 290,
        ("Santa Cruz de la Sierra", "San Ignacio de Velasco"): 370,
        ("Santa Cruz de la Sierra", "San José de Chiquitos"): 266,
        ("Santa Cruz de la Sierra", "Samaipata"): 120,
        ("Santa Cruz de la Sierra", "Lagunillas"): 277,
        ("Warnes", "Montero"): 22,
        ("Portachuelo", "Montero"): 19,
        ("Portachuelo", "Buena Vista"): 31,
        ("Concepción", "San Ignacio de Velasco"): 171,
        ("San Ignacio de Velasco", "San Matías"): 301,
        ("San Ignacio de Velasco", "San José de Chiquitos"): 207,
        ("San José de Chiquitos", "Puerto Suárez"): 365,
        ("Samaipata", "Comarapa"): 120,
        ("Samaipata", "Vallegrande"): 119,
    }
    real = {
        frozenset((NOMBRES[u], NOMBRES[v])): km for u, v, km in construir_grafo().aristas()
    }
    assert real == {frozenset(par): km for par, km in esperado.items()}


def test_indice_de() -> None:
    assert indice_de("Santa Cruz de la Sierra") == 0
    assert indice_de("Ascensión de Guarayos") == 14
    with pytest.raises(ValueError):
        indice_de("Cochabamba")
