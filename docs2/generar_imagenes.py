#!/usr/bin/env python3
"""Genera los dos grafos de la versión 2 (otra paleta y nodos en orden alfabético).

Lee los datos de grafos2/datos_santa_cruz.hpp y grafos2/datos_municipios.hpp, así que
los números de nodo de las imágenes son los mismos que usa el programa de la versión 2.
Las posiciones replican el esquema de docs/ (no está a escala).

    python3 docs2/generar_imagenes.py        (requiere matplotlib)
"""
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

POS_PROVINCIAS = {
    'Santa Cruz de la Sierra': (499, 514),
    'Warnes': (547, 405),
    'San Ignacio de Velasco': (921, 142),
    'Buena Vista': (293, 431),
    'San José de Chiquitos': (939, 560),
    'Portachuelo': (347, 338),
    'Lagunillas': (244, 855),
    'Vallegrande': (193, 737),
    'Samaipata': (284, 615),
    'Montero': (435, 347),
    'Concepción': (763, 126),
    'San Matías': (1183, 157),
    'Comarapa': (71, 534),
    'Puerto Suárez': (1243, 718),
    'Ascensión de Guarayos': (502, 95),
}
POS_MUNICIPIOS = {
    'Santa Cruz de la Sierra': (458, 494),
    'Warnes': (498, 401),
    'San Ignacio de Velasco': (825, 179),
    'Buena Vista': (277, 423),
    'San José de Chiquitos': (843, 533),
    'Portachuelo': (324, 345),
    'Lagunillas': (232, 779),
    'Vallegrande': (187, 681),
    'Samaipata': (268, 578),
    'Montero': (400, 352),
    'Concepción': (688, 164),
    'San Matías': (1057, 191),
    'Comarapa': (82, 510),
    'Puerto Suárez': (1109, 665),
    'Ascensión de Guarayos': (459, 137),
    'Cotoca': (520, 539),
    'Porongo': (336, 515),
    'La Guardia': (405, 549),
    'El Torno': (342, 593),
    'Okinawa Uno': (549, 334),
    'San Miguel de Velasco': (795, 247),
    'San Rafael de Velasco': (871, 245),
    'San Carlos': (243, 384),
    'Yapacaní': (169, 374),
    'San Juan de Yapacaní': (190, 300),
    'Pailón': (576, 479),
    'Roboré': (939, 621),
    'Santa Rosa del Sara': (265, 282),
    'Colpa Bélgica': (427, 424),
    'Cabezas': (376, 683),
    'Gutiérrez': (289, 730),
    'Camiri': (306, 803),
    'Cuevo': (275, 873),
    'Boyuibe': (413, 847),
    'El Trigal': (128, 634),
    'Moro Moro': (59, 660),
    'Postrer Valle': (259, 655),
    'Pucará': (118, 708),
    'Pampa Grande': (139, 557),
    'Mairana': (209, 531),
    'Quirusillas': (198, 606),
    'General Saavedra': (473, 328),
    'Mineros': (417, 274),
    'Fernández Alonso': (491, 255),
    'San Pedro': (314, 226),
    'San Javier': (606, 160),
    'San Ramón': (644, 226),
    'San Julián': (576, 262),
    'San Antonio de Lomerío': (717, 250),
    'Cuatro Cañadas': (639, 313),
    'Saipina': (68, 585),
    'Puerto Quijarro': (1117, 741),
    'El Carmen Rivero Tórrez': (1037, 687),
    'Urubichá': (530, 87),
    'El Puente': (533, 178),
}


def leer(ruta, nodos, aristas):
    txt = (RAIZ / ruta).read_text(encoding="utf-8")
    ns = re.findall(r'\{(\d+), "([^"]+)", "([^"]+)"\}', re.search(nodos + r" = \{(.*?)\n\};", txt, re.S).group(1))
    ar = re.findall(r"\{(\d+), (\d+), (\d+)\}", re.search(aristas + r" = \{(.*?)\n\};", txt, re.S).group(1))
    return [(int(i), c, p) for i, c, p in ns], [(int(a), int(b), int(w)) for a, b, w in ar]


def dibujar(nodos, aristas, pos, capitales, titulo, pie, salida, ancho, alto, radio, fuente, fuente_peso):
    fig, ax = plt.subplots(figsize=(ancho, alto), dpi=160)
    fig.patch.set_facecolor(FONDO)
    ax.set_facecolor(FONDO)
    xy = {i: (pos[c][0], -pos[c][1]) for i, c, _ in nodos}
    for u, v, w in aristas:
        (x1, y1), (x2, y2) = xy[u], xy[v]
        ax.plot([x1, x2], [y1, y2], color=ARISTA, lw=1.6, zorder=1)
        ax.text((x1 + x2) / 2, (y1 + y2) / 2, str(w), fontsize=fuente_peso, ha="center", va="center", color=TEXTO, zorder=3,
                bbox=dict(boxstyle="round,pad=0.18", fc=CAJA, ec=ARISTA, lw=0.7))
    for i, c, _ in nodos:
        x, y = xy[i]
        color = SANTA_CRUZ if c == "Santa Cruz de la Sierra" else (CAPITAL if c in capitales else MUNICIPIO)
        ax.scatter([x], [y], s=radio, color=color, zorder=4, edgecolors="white", linewidths=1.2)
        ax.text(x, y, str(i), color="white" if color != SANTA_CRUZ else TEXTO, fontsize=fuente, fontweight="bold", ha="center", va="center", zorder=5)
        ax.text(x, y - radio ** 0.5 * 1.1 - 8, c, fontsize=fuente, fontweight="bold", ha="center", va="top", color=TEXTO, zorder=5)
    ax.set_title(titulo, fontsize=fuente + 6, fontweight="bold", color=TEXTO)
    fig.text(0.01, 0.01, pie, fontsize=fuente, color=TEXTO)
    ax.axis("off")
    ax.margins(0.05)
    fig.tight_layout(rect=(0, 0.03, 1, 1))
    fig.savefig(RAIZ / salida, facecolor=FONDO)
    plt.close(fig)


def main():
    prov, ar_prov = leer("grafos2/datos_santa_cruz.hpp", "NODOS", "ARISTAS")
    mun, ar_mun = leer("grafos2/datos_municipios.hpp", "MUNICIPIOS", "ARISTAS_MUNICIPIOS")
    capitales = {c for _, c, _ in prov}
    dibujar(prov, ar_prov, POS_PROVINCIAS, capitales,
            "Red de las 15 provincias de Santa Cruz · V = 15, E = 17\nRutas más cortas sobre el grafo municipal, en km (estimados). Nodos en orden alfabético.",
            "Esquema no a escala. Morado: capitales de provincia; amarillo: Santa Cruz de la Sierra.",
            "docs2/grafo_provincias_santa_cruz_v2.png", 13, 9.2, 700, 7, 7)
    dibujar(mun, ar_mun, POS_MUNICIPIOS, capitales,
            "Red vial de 55 municipios del departamento de Santa Cruz (Bolivia)\nGrafo ponderado no dirigido · pesos en km (estimados) · V = 55, E = 62 · nodos en orden alfabético",
            "Esquema no a escala. Red simplificada. Morado/amarillo: capitales de provincia; coral: demás municipios.",
            "docs2/grafo_municipios_santa_cruz_v2.png", 12, 11, 330, 5, 4.5)


if __name__ == "__main__":
    main()
