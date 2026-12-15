"""Pruebas de la clase Grafo."""

from __future__ import annotations

import math

import pytest

from grafos import Grafo


def triangulo() -> Grafo:
    g = Grafo(3)
    g.agregar_arista(0, 1, 1)
    g.agregar_arista(1, 2, 2)
    g.agregar_arista(0, 2, 5)
    return g


def test_tamano_no_dirigido_cuenta_cada_arista_una_vez() -> None:
    g = triangulo()
    assert g.n_vertices == 3 and len(g) == 3
    assert g.n_aristas == 3
    assert "V=3" in repr(g) and "E=3" in repr(g)


def test_no_dirigido_guarda_ambos_sentidos() -> None:
    g = triangulo()
    assert (1, 1) in g.vecinos(0)
    assert (0, 1) in g.vecinos(1)


def test_dirigido_guarda_un_solo_sentido() -> None:
    g = Grafo(2, dirigido=True)
    g.agregar_arista(0, 1, 4)
    assert g.vecinos(0) == [(1, 4)]
    assert g.vecinos(1) == []
    assert g.n_aristas == 1


def test_dirigido_permite_ambos_sentidos_como_aristas_distintas() -> None:
    g = Grafo(2, dirigido=True)
    g.agregar_arista(0, 1, 4)
    g.agregar_arista(1, 0, 9)
    assert g.n_aristas == 2


def test_aristas_se_entregan_una_vez() -> None:
    assert sorted(triangulo().aristas()) == [(0, 1, 1), (0, 2, 5), (1, 2, 2)]


def test_vecinos_devuelve_copia() -> None:
    g = triangulo()
    g.vecinos(0).clear()
    assert len(g.vecinos(0)) == 2


@pytest.mark.parametrize("u", [-1, 3, 99])
def test_nodo_fuera_de_rango(u: int) -> None:
    g = triangulo()
    with pytest.raises(ValueError):
        g.validar_nodo(u)
    with pytest.raises(ValueError):
        g.agregar_arista(0, u, 1)


@pytest.mark.parametrize("u", [1.0, "1", None, True])
def test_nodo_de_tipo_invalido(u) -> None:
    with pytest.raises(ValueError):
        triangulo().validar_nodo(u)


def test_rechaza_lazos() -> None:
    with pytest.raises(ValueError):
        Grafo(2).agregar_arista(1, 1, 3)


def test_rechaza_aristas_repetidas_en_cualquier_orden() -> None:
    g = Grafo(2)
    g.agregar_arista(0, 1, 3)
    with pytest.raises(ValueError):
        g.agregar_arista(0, 1, 4)
    with pytest.raises(ValueError):
        g.agregar_arista(1, 0, 4)


@pytest.mark.parametrize("peso", [math.inf, -math.inf, math.nan, "3", None, True])
def test_rechaza_pesos_invalidos(peso) -> None:
    with pytest.raises(ValueError):
        Grafo(2).agregar_arista(0, 1, peso)


def test_acepta_pesos_negativos_y_cero() -> None:
    g = Grafo(3, dirigido=True)
    g.agregar_arista(0, 1, -2)
    g.agregar_arista(1, 2, 0)
    assert g.tiene_pesos_negativos()
    assert not triangulo().tiene_pesos_negativos()


@pytest.mark.parametrize("n", [-1, 2.5, "3", True])
def test_n_invalido(n) -> None:
    with pytest.raises(ValueError):
        Grafo(n)


def test_grafo_vacio_es_valido() -> None:
    g = Grafo(0)
    assert g.n_vertices == 0 and g.n_aristas == 0
    assert list(g.aristas()) == []
    assert g.a_matriz() == []


def test_nombres() -> None:
    g = Grafo(2, nombres=["A", "B"])
    assert g.nombre(1) == "B"
    assert Grafo(2).nombre(1) == "1"
    with pytest.raises(ValueError):
        Grafo(2, nombres=["solo uno"])


def test_matriz_no_dirigida_es_simetrica() -> None:
    m = triangulo().a_matriz()
    inf = math.inf
    assert m == [[0, 1, 5], [1, 0, 2], [5, 2, 0]]
    assert Grafo(2).a_matriz() == [[0, inf], [inf, 0]]


def test_matriz_dirigida_no_es_simetrica() -> None:
    g = Grafo(2, dirigido=True)
    g.agregar_arista(0, 1, 4)
    assert g.a_matriz() == [[0, 4], [math.inf, 0]]
