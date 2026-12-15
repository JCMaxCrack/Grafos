"""Grafo ponderado con representación de lista de adyacencia.

Los vértices son enteros ``0 .. n-1``. Cada vértice puede tener un nombre
opcional (por ejemplo, la capital de la provincia). El grafo puede ser no
dirigido (por defecto, como la red vial del proyecto) o dirigido (necesario
para probar pesos negativos en Bellman-Ford y Floyd-Warshall).

Restricciones, pensadas para que las tres implementaciones compartan el mismo
modelo:

* No se permiten lazos (``u == v``) ni aristas repetidas entre el mismo par.
* Los pesos deben ser números finitos. Se permiten pesos negativos: la clase
  solo describe el grafo, y es cada algoritmo quien decide si los acepta.
"""

from __future__ import annotations

import math
from collections.abc import Iterator, Sequence

Arista = tuple[int, int, float]


class Grafo:
    """Grafo ponderado de ``n`` vértices guardado como lista de adyacencia.

    Notación usada en el informe: ``V = n_vertices`` y ``E = n_aristas``.
    En un grafo no dirigido, cada arista cuenta una sola vez en ``E``
    aunque se guarde en las listas de sus dos extremos.
    """

    def __init__(
        self,
        n: int,
        dirigido: bool = False,
        nombres: Sequence[str] | None = None,
    ) -> None:
        if not isinstance(n, int) or isinstance(n, bool) or n < 0:
            raise ValueError(f"n debe ser un entero >= 0, se recibió {n!r}")
        if nombres is not None and len(nombres) != n:
            raise ValueError(
                f"se esperaban {n} nombres y se recibieron {len(nombres)}"
            )
        self.dirigido = dirigido
        self._nombres: list[str] | None = list(nombres) if nombres is not None else None
        self._ady: list[list[tuple[int, float]]] = [[] for _ in range(n)]
        self._pares: set[tuple[int, int]] = set()

    # ------------------------------------------------------------------
    # Tamaño
    # ------------------------------------------------------------------
    @property
    def n_vertices(self) -> int:
        """V: cantidad de vértices."""
        return len(self._ady)

    @property
    def n_aristas(self) -> int:
        """E: cantidad de aristas (una por cada par no dirigido)."""
        return len(self._pares)

    def __len__(self) -> int:
        return self.n_vertices

    def __repr__(self) -> str:
        tipo = "dirigido" if self.dirigido else "no dirigido"
        return f"Grafo({tipo}, V={self.n_vertices}, E={self.n_aristas})"

    # ------------------------------------------------------------------
    # Validación
    # ------------------------------------------------------------------
    def validar_nodo(self, u: int) -> None:
        """Lanza ``ValueError`` si ``u`` no es un vértice válido del grafo."""
        if not isinstance(u, int) or isinstance(u, bool):
            raise ValueError(f"el nodo debe ser un entero, se recibió {u!r}")
        if not 0 <= u < self.n_vertices:
            raise ValueError(
                f"nodo {u} fuera de rango; los nodos válidos son 0..{self.n_vertices - 1}"
            )

    # ------------------------------------------------------------------
    # Construcción
    # ------------------------------------------------------------------
    def agregar_arista(self, u: int, v: int, peso: float) -> None:
        """Agrega la arista ``u - v`` (o ``u -> v`` si el grafo es dirigido)."""
        self.validar_nodo(u)
        self.validar_nodo(v)
        if u == v:
            raise ValueError(f"no se permiten lazos (arista {u} - {u})")
        if not isinstance(peso, (int, float)) or isinstance(peso, bool) or not math.isfinite(peso):
            raise ValueError(f"el peso debe ser un número finito, se recibió {peso!r}")
        clave = (u, v) if self.dirigido else (min(u, v), max(u, v))
        if clave in self._pares:
            raise ValueError(f"la arista {u} - {v} ya existe")
        self._pares.add(clave)
        self._ady[u].append((v, peso))
        if not self.dirigido:
            self._ady[v].append((u, peso))

    # ------------------------------------------------------------------
    # Consulta
    # ------------------------------------------------------------------
    def vecinos(self, u: int) -> list[tuple[int, float]]:
        """Lista de pares ``(vecino, peso)`` de ``u``. Devuelve una copia."""
        self.validar_nodo(u)
        return list(self._ady[u])

    def aristas(self) -> Iterator[Arista]:
        """Itera cada arista una sola vez como ``(u, v, peso)``.

        En un grafo no dirigido se entrega con ``u < v``.
        """
        for u, lista in enumerate(self._ady):
            for v, peso in lista:
                if self.dirigido or u < v:
                    yield (u, v, peso)

    def tiene_pesos_negativos(self) -> bool:
        """``True`` si alguna arista tiene peso estrictamente negativo."""
        return any(peso < 0 for _, _, peso in self.aristas())

    def nombre(self, u: int) -> str:
        """Nombre del vértice, o ``str(u)`` si el grafo no tiene nombres."""
        self.validar_nodo(u)
        return self._nombres[u] if self._nombres is not None else str(u)

    def a_matriz(self) -> list[list[float]]:
        """Matriz de adyacencia ``V x V``.

        ``m[u][v]`` es el peso de la arista, ``math.inf`` si no existe y
        ``0`` en la diagonal. Útil para Floyd-Warshall y para comparar el
        uso de memoria de ambas representaciones (Fase 5).
        """
        n = self.n_vertices
        m = [[math.inf] * n for _ in range(n)]
        for u in range(n):
            m[u][u] = 0
        for u, v, peso in self.aristas():
            m[u][v] = peso
            if not self.dirigido:
                m[v][u] = peso
        return m
