#!/usr/bin/env python3
"""Máquina de Turing de una cinta para JFLAP: distancia total de una ruta.

Qué hace. La entrada es la ruta ya encontrada (por Dijkstra, Bellman-Ford o Floyd-Warshall)
escrita como la lista de los kilómetros de cada tramo, en unario y separados por '#':

    1^w1 # 1^w2 # ... # 1^wk          (por ejemplo, 30 + 22 km:  1{30}#1{22})

La máquina deja en la cinta 1^(w1+...+wk): la distancia total en unario. Si algún tramo se escribe
con 'x' (no existe esa carretera), la máquina se detiene en un estado que no es de aceptación
(rechaza), igual que el programa informa «no hay conexión». Con la cinta vacía (origen = destino)
acepta con 0 km.

Cómo. Recorre el primer bloque de 1 hasta el primer '#', lo cambia por '1' (así el primer bloque queda
unido al siguiente, con un 1 de más), vuelve al inicio, borra el primer 1 y repite. Cuando no quedan
'#' (llega a una celda en blanco) acepta. Cada separador cuesta O(n) pasos, así que toda la suma cuesta
O(k·n) pasos para k tramos y n celdas. Un tramo vacío (dos '#' seguidos) cuenta como 0 km.

Uso (desde la raíz de esta copia del proyecto):
    python3 docs/maquina_turing/maquina_turing.py escribir     # genera maquina_ruta.jff y entradas_jflap.txt
    python3 docs/maquina_turing/maquina_turing.py verificar    # prueba la máquina contra el grafo de esta copia
"""
import heapq
import re
import subprocess
import sys
from pathlib import Path

CARPETA = Path(__file__).resolve().parent
RAIZ = CARPETA.parent.parent
DISENO = "horizontal"  # solo cambia la posición de los estados al dibujarlos en JFLAP

BLANCO = " "
# estado: (nombre, x, y) por diseño
ESTADOS = ["q0", "q1", "q2", "q3", "q4"]
INICIAL, FINAL = "q0", "q3"
NOMBRES = {e: e for e in ESTADOS}  # q0 busca '#', q1 vuelve al inicio, q2 borra un 1, q3 acepta, q4 rechaza
# (estado, lee, escribe, movimiento, estado destino); ' ' es la celda en blanco
TRANSICIONES = [
    ("q0", "1", "1", "R", "q0"),
    ("q0", "#", "1", "L", "q1"),
    ("q0", "x", "x", "S", "q4"),
    ("q0", BLANCO, BLANCO, "S", "q3"),
    ("q1", "1", "1", "L", "q1"),
    ("q1", BLANCO, BLANCO, "R", "q2"),
    ("q2", "1", BLANCO, "R", "q0"),
]


def posiciones():
    if DISENO == "vertical":
        return {"q0": (120, 60), "q1": (120, 220), "q2": (120, 380), "q3": (340, 60), "q4": (340, 220)}
    return {"q0": (80, 120), "q1": (280, 120), "q2": (480, 120), "q3": (80, 300), "q4": (280, 300)}


def jff():
    pos = posiciones()
    sal = ['<?xml version="1.0" encoding="UTF-8" standalone="no"?><!--Created with JFLAP 6.4.--><structure>',
           "\t<type>turing</type>", "\t<automaton>", "\t\t<!--The list of states.-->"]
    for i, e in enumerate(ESTADOS):
        sal += [f'\t\t<block id="{i}" name="{NOMBRES[e]}">', f"\t\t\t<tag>Machine{i}</tag>",
                f"\t\t\t<x>{pos[e][0]:.1f}</x>", f"\t\t\t<y>{pos[e][1]:.1f}</y>"]
        if e == INICIAL:
            sal.append("\t\t\t<initial/>")
        if e == FINAL:
            sal.append("\t\t\t<final/>")
        sal.append("\t\t</block>")
    sal.append("\t\t<!--The list of transitions.-->")
    for o, lee, esc, mov, d in TRANSICIONES:
        celda = lambda s: "<{0}/>" if s == BLANCO else "<{0}>" + s + "</{0}>"
        sal += ["\t\t<transition>", f"\t\t\t<from>{ESTADOS.index(o)}</from>", f"\t\t\t<to>{ESTADOS.index(d)}</to>",
                "\t\t\t" + celda(lee).format("read"), "\t\t\t" + celda(esc).format("write"), f"\t\t\t<move>{mov}</move>", "\t\t</transition>"]
    sal += ["\t</automaton>", "</structure>", ""]
    return "\n".join(sal)


def ejecutar(entrada, limite=5_000_000):
    """Simula la máquina. Devuelve (acepta, cinta_final)."""
    tabla = {(o, l): (e, m, d) for o, l, e, m, d in TRANSICIONES}
    cinta = dict(enumerate(entrada))
    cab, estado, pasos = 0, INICIAL, 0
    while pasos < limite:
        clave = (estado, cinta.get(cab, BLANCO))
        if clave not in tabla:
            break
        esc, mov, estado = tabla[clave]
        if esc == BLANCO:
            cinta.pop(cab, None)
        else:
            cinta[cab] = esc
        cab += {"R": 1, "L": -1, "S": 0}[mov]
        pasos += 1
    else:
        raise RuntimeError("la máquina no se detuvo")
    texto = "".join(cinta.get(i, BLANCO) for i in range(min(cinta, default=0), max(cinta, default=-1) + 1)).strip()
    return estado == FINAL, texto


def cinta_de(pesos):
    """Tramos en km -> cinta de entrada; None marca un tramo inexistente."""
    return "#".join("x" if w is None else "1" * w for w in pesos)


# ---------------------------------------------------------------- datos de esta copia
def leer_datos(nombre_lista, nombre_aristas, archivo):
    txt = (RAIZ / "grafos" / archivo).read_text(encoding="utf-8")
    nodos = re.findall(r'\{(\d+), "([^"]+)", "([^"]+)"\}', re.search(nombre_lista + r" = \{(.*?)\n\};", txt, re.S).group(1))
    aristas = re.findall(r"\{(\d+), (\d+), (\d+)\}", re.search(nombre_aristas + r" = \{(.*?)\n\};", txt, re.S).group(1))
    return {int(i): c for i, c, _ in nodos}, [(int(a), int(b), int(w)) for a, b, w in aristas]


def camino_minimo(n, aristas, origen, destino):
    ady = {i: [] for i in range(n)}
    for a, b, w in aristas:
        ady[a].append((b, w))
        ady[b].append((a, w))
    dist, padre, cola = {origen: 0}, {}, [(0, origen)]
    while cola:
        d, u = heapq.heappop(cola)
        if d > dist.get(u, 1 << 60):
            continue
        for v, w in ady[u]:
            if d + w < dist.get(v, 1 << 60):
                dist[v], padre[v] = d + w, u
                heapq.heappush(cola, (d + w, v))
    if destino not in dist:
        return None, []
    ruta = [destino]
    while ruta[-1] != origen:
        ruta.append(padre[ruta[-1]])
    return dist[destino], ruta[::-1]


def tramos(ruta, aristas):
    peso = {}
    for a, b, w in aristas:
        peso[(a, b)] = peso[(b, a)] = w
    return [peso[(u, v)] for u, v in zip(ruta, ruta[1:])]


def ejemplos():
    nombres, aristas = leer_datos("NODOS", "ARISTAS", "datos_santa_cruz.hpp")
    por_nombre = {c: i for i, c in nombres.items()}
    casos = [("Santa Cruz de la Sierra", "Montero"), ("Santa Cruz de la Sierra", "Puerto Suárez"),
             ("Comarapa", "Vallegrande"), ("San Matías", "Puerto Suárez")]
    sal = []
    for a, b in casos:
        d, ruta = camino_minimo(len(nombres), aristas, por_nombre[a], por_nombre[b])
        sal.append((a, b, ruta, tramos(ruta, aristas), d, nombres))
    return sal


def escribir():
    (CARPETA / "maquina_ruta.jff").write_text(jff(), encoding="utf-8")
    lineas = []
    for a, b, ruta, tr, d, _ in ejemplos():
        lineas.append(cinta_de(tr))
    lineas.append(cinta_de([30, None]))  # un tramo que no existe: debe rechazar
    (CARPETA / "entradas_jflap.txt").write_text("\n".join(lineas) + "\n", encoding="utf-8")
    print("escrito: maquina_ruta.jff, entradas_jflap.txt")


def verificar():
    fallos = 0

    def comprobar(nombre, cond):
        nonlocal fallos
        if not cond:
            fallos += 1
            print("FALLO:", nombre)

    # 1) la máquina sola
    comprobar("cinta vacía acepta con 0", ejecutar("") == (True, ""))
    comprobar("un tramo", ejecutar("1" * 7) == (True, "1" * 7))
    comprobar("30#22", ejecutar(cinta_de([30, 22])) == (True, "1" * 52))
    comprobar("tramo inexistente rechaza", ejecutar(cinta_de([30, None, 5]))[0] is False)
    comprobar("x al inicio rechaza", ejecutar(cinta_de([None, 4]))[0] is False)
    comprobar("tramo vacío cuenta 0", ejecutar("1##1") == (True, "11"))
    comprobar("separador solo", ejecutar("#") == (True, ""))
    import random
    random.seed(7)
    for _ in range(300):
        ws = [random.randint(1, 40) for _ in range(random.randint(1, 8))]
        ok, cinta = ejecutar(cinta_de(ws))
        comprobar(f"suma {ws}", ok and cinta == "1" * sum(ws))
    print("máquina sola: 307 comprobaciones")

    # 2) contra el grafo de provincias de esta copia: las 225 parejas
    nombres, aristas = leer_datos("NODOS", "ARISTAS", "datos_santa_cruz.hpp")
    pares = 0
    for o in nombres:
        for d in nombres:
            dist, ruta = camino_minimo(len(nombres), aristas, o, d)
            ok, cinta = ejecutar(cinta_de(tramos(ruta, aristas)))
            comprobar(f"provincias {o}->{d}", ok and len(cinta) == dist)
            pares += 1
    print(f"provincias: {pares} parejas, la máquina suma igual que Dijkstra")

    # 3) contra el grafo de 55 municipios: todas las rutas desde Santa Cruz de la Sierra
    nm, am = leer_datos("MUNICIPIOS", "ARISTAS_MUNICIPIOS", "datos_municipios.hpp")
    sc = next(i for i, c in nm.items() if c == "Santa Cruz de la Sierra")
    for d in nm:
        dist, ruta = camino_minimo(len(nm), am, sc, d)
        ok, cinta = ejecutar(cinta_de(tramos(ruta, am)))
        comprobar(f"municipios {sc}->{d}", ok and len(cinta) == dist)
    print(f"municipios: {len(nm)} rutas desde Santa Cruz de la Sierra")

    # 4) contra el programa en C++, si está compilado (make build/programa)
    binario = RAIZ / "build" / "programa"
    if binario.exists():
        prov = {c: i for i, c in nombres.items()}
        cruzados = 0
        for a, b, ruta, tr, d, _ in ejemplos():
            for alg in ("dijkstra", "bf", "fw"):
                r = subprocess.run([str(binario), "ruta", a, b, alg], capture_output=True, text=True)
                m = re.search(r"(\d+(?:\.\d+)?) km", re.sub(r"\x1b\[[0-9;]*m", "", r.stdout.split("Distancia total:")[-1] if "Distancia total:" in r.stdout else r.stdout))
                ok, cinta = ejecutar(cinta_de(tr))
                comprobar(f"programa {alg} {a}->{b}", bool(m) and int(float(m.group(1))) == len(cinta) and ok)
                cruzados += 1
        print(f"programa en C++: {cruzados} consultas coinciden con la máquina")
    else:
        print("programa en C++: no compilado (ejecute `make build/programa` para esta comprobación)")
    print("TODO CORRECTO" if fallos == 0 else f"{fallos} FALLOS")
    return 0 if fallos == 0 else 1


if __name__ == "__main__":
    modo = sys.argv[1] if len(sys.argv) > 1 else "verificar"
    sys.exit({"escribir": lambda: (escribir(), 0)[1], "verificar": verificar}.get(modo, verificar)())
