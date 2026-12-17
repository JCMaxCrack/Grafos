"""Gráficas del experimento (versión 2): lee resultados.csv y escribe grafica_tiempos.png y grafica_operaciones.png.

Mismos datos que la versión 1, con otro aspecto: paneles apilados en vertical (dispersos arriba,
densos abajo), fondo crema, paleta morado / coral / verde azulado y líneas discontinuas con
marcas distintas.

Uso: python3 docs/experimentos/graficar.py docs/experimentos"""
import csv, sys, statistics as st
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

FONDO, TEXTO, REJILLA = "#FFF8EC", "#2B2B2B", "#C9B99A"
carpeta = sys.argv[1] if len(sys.argv) > 1 else "."
datos = {}
for f in csv.DictReader(open(f"{carpeta}/resultados.csv")):
    clave = (f["tipo"], f["algoritmo"], int(f["n"]))
    datos.setdefault(clave, []).append((float(f["tiempo_ms"]), float(f["operaciones"])))

# algoritmo: (color, marca, estilo de línea, nombre en la leyenda)
estilos = {
    "dijkstra": ("#1B998B", "D", "--", "Dijkstra"),
    "bellman_ford": ("#E4572E", "P", "-.", "Bellman-Ford"),
    "floyd_warshall": ("#5B2A86", "X", ":", "Floyd-Warshall"),
}
for campo, titulo, archivo in [(0, "Tiempo mediano (ms)", "grafica_tiempos.png"), (1, "Operaciones medianas", "grafica_operaciones.png")]:
    fig, ejes = plt.subplots(2, 1, figsize=(7, 8), sharex=True)
    fig.patch.set_facecolor(FONDO)
    for eje, tipo in zip(ejes, ["dispersa", "densa"]):
        eje.set_facecolor(FONDO)
        for alg, (color, marca, trazo, nombre) in estilos.items():
            ns = sorted(n for (t, a, n) in datos if t == tipo and a == alg)
            if ns:
                eje.plot(ns, [st.median(v[campo] for v in datos[(tipo, alg, n)]) for n in ns], color=color, marker=marca,
                         linestyle=trazo, linewidth=2, markersize=8, label=nombre)
        eje.set_xscale("log"); eje.set_yscale("log")
        eje.set_title(f"Grafos {tipo}s", loc="left", color=TEXTO, fontweight="bold")
        eje.set_ylabel(titulo, color=TEXTO)
        eje.grid(True, which="both", color=REJILLA, alpha=.5)
        eje.tick_params(colors=TEXTO)
        for lado in ("top", "right"):
            eje.spines[lado].set_visible(False)
        eje.legend(frameon=True, facecolor=FONDO, edgecolor=REJILLA)
    ejes[1].set_xlabel("V (vértices)", color=TEXTO)
    fig.tight_layout(); fig.savefig(f"{carpeta}/{archivo}", dpi=130, facecolor=FONDO)
