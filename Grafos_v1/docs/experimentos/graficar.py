"""Gráficas del experimento: lee resultados.csv y escribe grafica_tiempos.png y grafica_operaciones.png.
Uso: python3 docs/experimentos/graficar.py docs/experimentos"""
import csv, sys, statistics as st
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

carpeta = sys.argv[1] if len(sys.argv) > 1 else "."
datos = {}
for f in csv.DictReader(open(f"{carpeta}/resultados.csv")):
    clave = (f["tipo"], f["algoritmo"], int(f["n"]))
    datos.setdefault(clave, []).append((float(f["tiempo_ms"]), float(f["operaciones"])))

estilos = {"dijkstra": "o-", "bellman_ford": "s-", "floyd_warshall": "^-"}
for indice, (campo, titulo, archivo) in enumerate([(0, "Tiempo mediano (ms)", "grafica_tiempos.png"), (1, "Operaciones medianas", "grafica_operaciones.png")]):
    fig, ejes = plt.subplots(1, 2, figsize=(10, 4), sharey=True)
    for eje, tipo in zip(ejes, ["dispersa", "densa"]):
        for alg, marca in estilos.items():
            ns = sorted(n for (t, a, n) in datos if t == tipo and a == alg)
            if ns:
                eje.plot(ns, [st.median(v[campo] for v in datos[(tipo, alg, n)]) for n in ns], marca, label=alg)
        eje.set_xscale("log"); eje.set_yscale("log")
        eje.set_title(f"Grafos {tipo}s"); eje.set_xlabel("V (vértices)"); eje.grid(True, which="both", alpha=.3)
    ejes[0].set_ylabel(titulo); ejes[0].legend()
    fig.tight_layout(); fig.savefig(f"{carpeta}/{archivo}", dpi=130)
