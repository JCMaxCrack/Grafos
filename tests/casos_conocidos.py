"""Casos de prueba con respuesta conocida, compartidos por los 3 algoritmos.

Cada caso fija el grafo, el par origen-destino y la respuesta esperada
``(distancia, ruta)``. Las respuestas se derivaron a mano y se contrastan con
un oráculo de fuerza bruta (``tests/oraculo.py``) en ``test_casos_conocidos.py``.

En ningún caso hay empates entre rutas óptimas, por lo que la ruta esperada es
única y se puede comparar exacta.

Convención de la respuesta:

* ``distancia is None``: la distancia no está definida (ciclo negativo).
* ``distancia == math.inf`` y ``ruta == ()``: no hay conexión.
* ``errores``: excepción que debe lanzar cada algoritmo que NO devuelve
  respuesta en ese caso (clave = nombre en ``ALGORITMOS``).
"""

from __future__ import annotations

import math
from collections.abc import Callable, Mapping
from dataclasses import dataclass, field

from grafos.datos_santa_cruz import NOMBRES, construir_grafo, indice_de
from grafos.errores import CicloNegativoError, PesoNegativoError
from grafos.grafo import Grafo


@dataclass(frozen=True)
class Caso:
    nombre: str
    descripcion: str
    construir: Callable[[], Grafo]
    origen: int
    destino: int
    distancia: float | None
    ruta: tuple[int, ...] | None
    errores: Mapping[str, type[Exception]] = field(default_factory=dict)


# ----------------------------------------------------------------------
# Constructores de grafos
# ----------------------------------------------------------------------
def _red_con_nodo_aislado() -> Grafo:
    """Red de Santa Cruz más un nodo 15 sin ninguna arista (solo para pruebas)."""
    g = Grafo(16, nombres=[*NOMBRES, "Nodo aislado (prueba)"])
    for u, v, km in construir_grafo().aristas():
        g.agregar_arista(u, v, km)
    return g


def _triangulo() -> Grafo:
    """0-1 (1), 1-2 (1), 0-2 (5): el camino directo 0-2 NO es el mejor."""
    g = Grafo(3)
    g.agregar_arista(0, 1, 1)
    g.agregar_arista(1, 2, 1)
    g.agregar_arista(0, 2, 5)
    return g


def _dos_componentes() -> Grafo:
    """Componentes {0,1} y {2,3} sin conexión entre ellas."""
    g = Grafo(4)
    g.agregar_arista(0, 1, 7)
    g.agregar_arista(2, 3, 2)
    return g


def _dirigido_asimetrico() -> Grafo:
    """Cadena dirigida 0 -> 1 -> 2: se puede ir hacia adelante, no hacia atrás."""
    g = Grafo(3, dirigido=True)
    g.agregar_arista(0, 1, 3)
    g.agregar_arista(1, 2, 4)
    return g


def _un_solo_nodo() -> Grafo:
    return Grafo(1)


def _arista_negativa_sin_ciclo() -> Grafo:
    """Dirigido: 0->1 (4), 0->2 (5), 2->1 (-3). El mejor 0->1 es 5 + (-3) = 2."""
    g = Grafo(3, dirigido=True)
    g.agregar_arista(0, 1, 4)
    g.agregar_arista(0, 2, 5)
    g.agregar_arista(2, 1, -3)
    return g


def _ciclo_negativo_alcanzable() -> Grafo:
    """Dirigido: 0->1 (1), 1->2 (-2), 2->1 (-2), 2->3 (1). El ciclo 1<->2 vale -4."""
    g = Grafo(4, dirigido=True)
    g.agregar_arista(0, 1, 1)
    g.agregar_arista(1, 2, -2)
    g.agregar_arista(2, 1, -2)
    g.agregar_arista(2, 3, 1)
    return g


def _ciclo_negativo_inalcanzable() -> Grafo:
    """Dirigido: 0->1 (5) y, aparte, el ciclo negativo 2<->3 que 0 no puede alcanzar."""
    g = Grafo(4, dirigido=True)
    g.agregar_arista(0, 1, 5)
    g.agregar_arista(2, 3, -1)
    g.agregar_arista(3, 2, -1)
    return g


def _arista_negativa_no_dirigida() -> Grafo:
    """No dirigido con 0-1 (-1): ir y volver por ella es un ciclo negativo."""
    g = Grafo(2)
    g.agregar_arista(0, 1, -1)
    return g


# ----------------------------------------------------------------------
# Casos
# ----------------------------------------------------------------------
_SC = indice_de("Santa Cruz de la Sierra")
_MONTERO = indice_de("Montero")
_SAN_IGNACIO = indice_de("San Ignacio de Velasco")
_CONCEPCION = indice_de("Concepción")
_SAN_JOSE = indice_de("San José de Chiquitos")
_PUERTO_SUAREZ = indice_de("Puerto Suárez")
_SAN_MATIAS = indice_de("San Matías")
_PORTACHUELO = indice_de("Portachuelo")
_WARNES = indice_de("Warnes")
_BUENA_VISTA = indice_de("Buena Vista")
_SAMAIPATA = indice_de("Samaipata")
_COMARAPA = indice_de("Comarapa")
_VALLEGRANDE = indice_de("Vallegrande")
_GUARAYOS = indice_de("Ascensión de Guarayos")

_NEG_DIJKSTRA = {"dijkstra": PesoNegativoError}

CASOS: list[Caso] = [
    # --- Red real de Santa Cruz --------------------------------------------
    Caso(
        "sc_montero",
        "Santa Cruz -> Montero: 30 + 22 por Warnes le gana a 73 + 19 por Portachuelo.",
        construir_grafo, _SC, _MONTERO, 52, (_SC, _WARNES, _MONTERO),
    ),
    Caso(
        "sc_san_ignacio",
        "Santa Cruz -> San Ignacio: la arista directa (370) es la mejor opción.",
        construir_grafo, _SC, _SAN_IGNACIO, 370, (_SC, _SAN_IGNACIO),
    ),
    Caso(
        "concepcion_san_jose",
        "Concepción -> San José: 171 + 207 por San Ignacio, no 290 + 266 por Santa Cruz.",
        construir_grafo, _CONCEPCION, _SAN_JOSE, 378,
        (_CONCEPCION, _SAN_IGNACIO, _SAN_JOSE),
    ),
    Caso(
        "puerto_suarez_san_matias",
        "Puerto Suárez -> San Matías: 365 + 207 + 301, tres tramos.",
        construir_grafo, _PUERTO_SUAREZ, _SAN_MATIAS, 873,
        (_PUERTO_SUAREZ, _SAN_JOSE, _SAN_IGNACIO, _SAN_MATIAS),
    ),
    Caso(
        "sc_portachuelo_atajo",
        "Santa Cruz -> Portachuelo: la arista directa vale 73, pero 30 + 22 + 19 = 71 "
        "por Warnes y Montero es más corta.",
        construir_grafo, _SC, _PORTACHUELO, 71,
        (_SC, _WARNES, _MONTERO, _PORTACHUELO),
    ),
    Caso(
        "warnes_portachuelo",
        "Warnes -> Portachuelo: 22 + 19 por Montero, no 30 + 73 por Santa Cruz.",
        construir_grafo, _WARNES, _PORTACHUELO, 41,
        (_WARNES, _MONTERO, _PORTACHUELO),
    ),
    Caso(
        "buena_vista_samaipata",
        "Buena Vista -> Samaipata: ruta de 5 tramos que usa el atajo de Portachuelo.",
        construir_grafo, _BUENA_VISTA, _SAMAIPATA, 222,
        (_BUENA_VISTA, _PORTACHUELO, _MONTERO, _WARNES, _SC, _SAMAIPATA),
    ),
    Caso(
        "comarapa_vallegrande",
        "Comarapa -> Vallegrande: ambos cuelgan de Samaipata (120 + 119).",
        construir_grafo, _COMARAPA, _VALLEGRANDE, 239,
        (_COMARAPA, _SAMAIPATA, _VALLEGRANDE),
    ),
    Caso(
        "san_jose_concepcion_inversa",
        "San José -> Concepción: el grafo es no dirigido, la distancia es simétrica (378).",
        construir_grafo, _SAN_JOSE, _CONCEPCION, 378,
        (_SAN_JOSE, _SAN_IGNACIO, _CONCEPCION),
    ),
    Caso(
        "san_matias_guarayos_par_mas_lejano",
        "San Matías -> Guarayos: 301 + 370 + 296 = 967, el par más distante de la red.",
        construir_grafo, _SAN_MATIAS, _GUARAYOS, 967,
        (_SAN_MATIAS, _SAN_IGNACIO, _SC, _GUARAYOS),
    ),
    Caso(
        "origen_igual_destino",
        "Origen = destino: distancia 0 y ruta de un solo nodo.",
        construir_grafo, _SC, _SC, 0, (_SC,),
    ),
    # --- Casos límite -------------------------------------------------------
    Caso(
        "nodo_aislado_como_destino",
        "Red de Santa Cruz más un nodo 15 aislado: Santa Cruz -> nodo aislado, sin conexión.",
        _red_con_nodo_aislado, _SC, 15, math.inf, (),
    ),
    Caso(
        "nodo_aislado_como_origen",
        "Desde el nodo aislado hacia Santa Cruz tampoco hay conexión.",
        _red_con_nodo_aislado, 15, _SC, math.inf, (),
    ),
    Caso(
        "nodo_aislado_a_si_mismo",
        "Un nodo aislado hacia sí mismo: distancia 0 aunque no tenga aristas.",
        _red_con_nodo_aislado, 15, 15, 0, (15,),
    ),
    Caso(
        "grafo_de_un_solo_nodo",
        "Grafo mínimo de un solo nodo, origen = destino.",
        _un_solo_nodo, 0, 0, 0, (0,),
    ),
    Caso(
        "dos_componentes",
        "Dos componentes separadas: 0 no llega a 3.",
        _dos_componentes, 0, 3, math.inf, (),
    ),
    Caso(
        "triangulo_gana_el_desvio",
        "0-2 directo vale 5, pero 0-1-2 vale 2.",
        _triangulo, 0, 2, 2, (0, 1, 2),
    ),
    Caso(
        "dirigido_hacia_adelante",
        "Grafo dirigido: 0 -> 2 recorre la cadena (3 + 4 = 7).",
        _dirigido_asimetrico, 0, 2, 7, (0, 1, 2),
    ),
    Caso(
        "dirigido_hacia_atras",
        "Grafo dirigido: 2 -> 0 no existe, las aristas solo van hacia adelante.",
        _dirigido_asimetrico, 2, 0, math.inf, (),
    ),
    # --- Pesos negativos (solo Bellman-Ford y Floyd-Warshall) -------------------
    Caso(
        "arista_negativa_sin_ciclo",
        "0 -> 1: el desvío 5 + (-3) = 2 vence a la arista directa de 4. "
        "Dijkstra no aplica (rechaza pesos negativos).",
        _arista_negativa_sin_ciclo, 0, 1, 2, (0, 2, 1), _NEG_DIJKSTRA,
    ),
    Caso(
        "ciclo_negativo_alcanzable",
        "El ciclo 1 <-> 2 (-4) está en el camino 0 -> 3: la distancia no está definida.",
        _ciclo_negativo_alcanzable, 0, 3, None, None,
        {
            **_NEG_DIJKSTRA,
            "bellman_ford": CicloNegativoError,
            "floyd_warshall": CicloNegativoError,
        },
    ),
    Caso(
        "ciclo_negativo_inalcanzable",
        "Hay un ciclo negativo, pero 0 no puede llegar a él: 0 -> 1 vale 5 y está bien definida.",
        _ciclo_negativo_inalcanzable, 0, 1, 5, (0, 1), _NEG_DIJKSTRA,
    ),
    Caso(
        "arista_negativa_no_dirigida",
        "No dirigido, 0-1 = -1: ir y volver es un ciclo negativo, no hay mínimo.",
        _arista_negativa_no_dirigida, 0, 1, None, None,
        {
            **_NEG_DIJKSTRA,
            "bellman_ford": CicloNegativoError,
            "floyd_warshall": CicloNegativoError,
        },
    ),
]
