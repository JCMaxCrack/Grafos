"""Red vial simplificada de las 15 provincias del departamento de Santa Cruz.

Es el grafo de la Fase 1 (``docs/grafo_provincias_santa_cruz.png``):

* Nodos: capital de cada provincia (numeradas 0-14).
* Aristas: conexión vial directa entre capitales, no dirigida.
* Peso: distancia en kilómetros.

IMPORTANTE: es una red SIMPLIFICADA, no el mapa vial completo. El esquema del
grafo está "no a escala" y solo incluye 17 conexiones.
"""

from __future__ import annotations

from .grafo import Grafo

#: Unidad de los pesos.
UNIDAD = "km"

#: Pendiente de confirmar por el equipo: de dónde salen las distancias.
FUENTE = "Red simplificada definida en la Fase 1 del proyecto (fuente de las distancias por documentar)."

#: (índice, capital, provincia)
NODOS: list[tuple[int, str, str]] = [
    (0, "Santa Cruz de la Sierra", "Andrés Ibáñez"),
    (1, "Warnes", "Warnes"),
    (2, "San Ignacio de Velasco", "Velasco"),
    (3, "Buena Vista", "Ichilo"),
    (4, "San José de Chiquitos", "Chiquitos"),
    (5, "Portachuelo", "Sara"),
    (6, "Lagunillas", "Cordillera"),
    (7, "Vallegrande", "Vallegrande"),
    (8, "Samaipata", "Florida"),
    (9, "Montero", "Obispo Santistevan"),
    (10, "Concepción", "Ñuflo de Chávez"),
    (11, "San Matías", "Ángel Sandoval"),
    (12, "Comarapa", "Caballero"),
    (13, "Puerto Suárez", "Germán Busch"),
    (14, "Ascensión de Guarayos", "Guarayos"),
]

#: (nodo u, nodo v, kilómetros)
ARISTAS: list[tuple[int, int, int]] = [
    (0, 1, 30),
    (0, 2, 370),
    (0, 4, 266),
    (0, 5, 73),
    (0, 6, 277),
    (0, 8, 120),
    (0, 10, 290),
    (0, 14, 296),
    (1, 9, 22),
    (2, 4, 207),
    (2, 10, 171),
    (2, 11, 301),
    (3, 5, 31),
    (4, 13, 365),
    (5, 9, 19),
    (7, 8, 119),
    (8, 12, 120),
]

#: Atajo con los nombres de las capitales, por índice.
NOMBRES: list[str] = [capital for _, capital, _ in NODOS]


def construir_grafo() -> Grafo:
    """Construye un grafo nuevo (no dirigido, 15 nodos, 17 aristas)."""
    g = Grafo(len(NODOS), dirigido=False, nombres=NOMBRES)
    for u, v, km in ARISTAS:
        g.agregar_arista(u, v, km)
    return g


def indice_de(capital: str) -> int:
    """Índice del nodo a partir del nombre exacto de su capital."""
    for i, nombre, _ in NODOS:
        if nombre == capital:
            return i
    raise ValueError(f"capital desconocida: {capital!r}")
