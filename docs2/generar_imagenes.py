#!/usr/bin/env python3
"""Genera los dos grafos de la versión 2 (otra paleta y nodos en orden alfabético).

Lee los datos de grafos2/datos_santa_cruz.hpp y grafos2/datos_municipios.hpp, así que
los números de nodo de las imágenes son los mismos que usa el programa de la versión 2.
Provincias: disposición circular, nodos en sentido horario desde arriba en orden de número
(alfabético). Municipios: árbol radial con Santa Cruz de la Sierra al centro y un anillo por
saltos de distancia. Ambas difieren de docs/, que dibuja el esquema geográfico.

    python3 docs2/generar_imagenes.py        (requiere matplotlib)
"""
import math
import re
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RAIZ = Path(__file__).resolve().parent.parent

# Paleta de la versión 2 (la versión 1 usa gris oscuro, azul y rojo).
FONDO = "#FFF8EC"
ARISTA = "#1B998B"
CAPITAL = "#5B2A86"
MUNICIPIO = "#E4572E"
SANTA_CRUZ = "#F5A623"
TEXTO = "#2B2B2B"
CAJA = "#E8F6F3"



def leer(ruta, nodos, aristas):
    txt = (RAIZ / ruta).read_text(encoding="utf-8")
    ns = re.findall(r'\{(\d+), "([^"]+)", "([^"]+)"\}', re.search(nodos + r" = \{(.*?)\n\};", txt, re.S).group(1))
    ar = re.findall(r"\{(\d+), (\d+), (\d+)\}", re.search(aristas + r" = \{(.*?)\n\};", txt, re.S).group(1))
    return [(int(i), c, p) for i, c, p in ns], [(int(a), int(b), int(w)) for a, b, w in ar]


def posiciones_radiales(nodos, aristas, centro, paso=48.0):
    """Árbol radial: anillo = saltos desde el centro; cada rama ocupa un sector según sus hojas."""
    ady = {i: [] for i, _, _ in nodos}
    for u, v, _ in aristas:
        ady[u].append(v)
        ady[v].append(u)
    nivel, padre, orden = {centro: 0}, {centro: None}, [centro]
    for u in orden:
        for v in sorted(ady[u]):
            if v not in nivel:
                nivel[v], padre[v] = nivel[u] + 1, u
                orden.append(v)
    hijos = {i: [v for v in orden if padre.get(v) == i] for i in nivel}
    hojas = {}
    for u in reversed(orden):
        hojas[u] = max(1, sum(hojas[h] for h in hijos[u]))
    ang, xy = {}, {}

    def colocar(u, a0, a1):
        a = (a0 + a1) / 2
        ang[u] = a
        xy[u] = (nivel[u] * paso * math.cos(a), nivel[u] * paso * math.sin(a))
        pos = a0
        for h in hijos[u]:
            ancho = (a1 - a0) * hojas[h] / hojas[u]
            colocar(h, pos, pos + ancho)
            pos += ancho

    colocar(centro, math.pi / 2, math.pi / 2 + 2 * math.pi)
    return xy, ang, max(nivel.values()) * paso


def dibujar(nodos, aristas, capitales, titulo, pie, salida, lado, radio, fuente, fuente_peso, radial=False):
    n = len(nodos)
    fig, ax = plt.subplots(figsize=(lado, lado * (0.62 if radial else 0.93)), dpi=150)
    fig.patch.set_facecolor(FONDO)
    ax.set_facecolor(FONDO)
    R = 100.0
    if radial:
        centro = next(i for i, c, _ in nodos if c == "Santa Cruz de la Sierra")
        xy, ang, R = posiciones_radiales(nodos, aristas, centro)
    else:
        ang = {i: math.pi / 2 - 2 * math.pi * k / n for k, (i, _, _) in enumerate(nodos)}
        xy = {i: (R * math.cos(a), R * math.sin(a)) for i, a in ang.items()}
    for u, v, w in aristas:
        (x1, y1), (x2, y2) = xy[u], xy[v]
        ax.plot([x1, x2], [y1, y2], color=ARISTA, lw=1.4, alpha=0.85, zorder=1)
    for u, v, w in aristas:
        (x1, y1), (x2, y2) = xy[u], xy[v]
        f = 0.5
        ax.text(x1 + (x2 - x1) * f, y1 + (y2 - y1) * f, str(w), fontsize=fuente_peso, ha="center", va="center", color=TEXTO, zorder=3,
                bbox=dict(boxstyle="round,pad=0.15", fc=CAJA, ec=ARISTA, lw=0.6))
    for i, c, _ in nodos:
        x, y = xy[i]
        es_sc = c == "Santa Cruz de la Sierra"
        color = SANTA_CRUZ if es_sc else (CAPITAL if c in capitales else MUNICIPIO)
        marca = "s" if c in capitales else "o"
        ax.scatter([x], [y], s=radio, color=color, marker=marca, zorder=4, edgecolors="white", linewidths=1.2)
        ax.text(x, y, str(i), color=TEXTO if es_sc else "white", fontsize=fuente, fontweight="bold", ha="center", va="center", zorder=5)
        a = ang[i]
        if radial:
            lx, ly = x + 7 * math.cos(a), y + 7 * math.sin(a) - 2
        else:
            lx, ly = (R + 12) * math.cos(a), (R + 12) * math.sin(a)
        ha = "left" if math.cos(a) > 0.15 else ("right" if math.cos(a) < -0.15 else "center")
        va = "bottom" if math.sin(a) > 0.9 else ("top" if math.sin(a) < -0.9 else "center")
        ax.text(lx, ly, c, fontsize=fuente, fontweight="bold", ha=ha, va=va, color=TEXTO, zorder=5)
    ax.set_title(titulo, fontsize=fuente + 6, fontweight="bold", color=TEXTO)
    fig.text(0.01, 0.01, pie, fontsize=fuente, color=TEXTO)
    ax.set_aspect("equal")
    if radial:
        xs = [p[0] for p in xy.values()]
        ys = [p[1] for p in xy.values()]
        ax.set_xlim(min(xs) - 70, max(xs) + 70)
        ax.set_ylim(min(ys) - 25, max(ys) + 25)
    else:
        ax.set_xlim(-175, 175)
        ax.set_ylim(-125, 125)
    ax.axis("off")
    fig.tight_layout(rect=(0, 0.03, 1, 1))
    fig.savefig(RAIZ / salida, facecolor=FONDO)
    plt.close(fig)


def main():
    prov, ar_prov = leer("grafos2/datos_santa_cruz.hpp", "NODOS", "ARISTAS")
    mun, ar_mun = leer("grafos2/datos_municipios.hpp", "MUNICIPIOS", "ARISTAS_MUNICIPIOS")
    capitales = {c for _, c, _ in prov}
    dibujar(prov, ar_prov, capitales,
            "Red de las 15 provincias de Santa Cruz · V = 15, E = 17\nDisposición circular, nodos en orden alfabético. Pesos en km (estimados).",
            "Cuadrados morados: capitales de provincia; amarillo: Santa Cruz de la Sierra. Esquema no a escala.",
            "docs2/grafo_provincias_santa_cruz_v2.png", 13, 520, 9, 8)
    dibujar(mun, ar_mun, capitales,
            "Red vial de 55 municipios de Santa Cruz (Bolivia) · V = 55, E = 62\nÁrbol radial desde Santa Cruz de la Sierra, nodos en orden alfabético. Pesos en km (estimados).",
            "Cuadrados: capitales de provincia; círculos coral: demás municipios; amarillo: Santa Cruz de la Sierra. Esquema no a escala.",
            "docs2/grafo_municipios_santa_cruz_v2.png", 18, 190, 5, 4.5, radial=True)


if __name__ == "__main__":
    main()
