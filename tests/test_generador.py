"""El generador existe con su firma; se implementa en la Fase 5."""

from __future__ import annotations

import inspect

from grafos import Grafo
from grafos.generador import generar_grafo


def test_firma_del_generador() -> None:
    parametros = list(inspect.signature(generar_grafo).parameters)
    assert parametros == ["n", "densidad", "semilla", "peso_min", "peso_max", "dirigido"]


def test_se_puede_llamar() -> None:
    """Fase 2: lanza NotImplementedError. Desde la Fase 5 debe devolver un Grafo."""
    try:
        g = generar_grafo(10, 0.5, semilla=1)
    except NotImplementedError:
        return
    assert isinstance(g, Grafo) and g.n_vertices == 10
