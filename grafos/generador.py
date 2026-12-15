"""Generador de grafos sintéticos para la experimentación (Fases 5 y 6).

Los grafos generados son datos de PRUEBA, no una red vial real, y así deben
identificarse en el informe.
"""

from .grafo import Grafo


def generar_grafo(
    n: int,
    densidad: float,
    semilla: int,
    peso_min: int = 1,
    peso_max: int = 100,
    dirigido: bool = False,
) -> Grafo:
    """Genera un grafo sintético reproducible.

    Contrato provisional, que se cierra junto con el protocolo del
    experimento en la Fase 5:

    * ``n``: cantidad de vértices (por ejemplo 100, 500, 1000, 5000).
    * ``densidad``: fracción, entre 0 y 1, de las aristas posibles que existen
      (``E = densidad * n * (n - 1) / 2`` en no dirigido).
    * ``semilla``: misma semilla y mismos parámetros -> mismo grafo exacto.
    * Los pesos son enteros uniformes en ``[peso_min, peso_max]``.
    * El grafo resultante es conexo, para que cualquier par origen-destino
      tenga respuesta.

    Pendiente: se implementa en la Fase 5.
    """
    raise NotImplementedError("El generador se implementa en la Fase 5")
