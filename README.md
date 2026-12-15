# Grafos: rutas óptimas entre provincias de Santa Cruz

Proyecto final de Algoritmos y Complejidad. Encuentra el camino de menor distancia entre dos provincias del departamento de Santa Cruz (Bolivia) con tres algoritmos de caminos mínimos: **Dijkstra**, **Bellman-Ford** y **Floyd-Warshall**. Se compara su complejidad teórica con mediciones en grafos sintéticos.

La red es una versión **simplificada**: 15 nodos (capitales de provincia) y 17 aristas con distancias en km. El esquema no está a escala.

![Red vial de las 15 provincias](docs/grafo_provincias_santa_cruz.png)

## Estado

| Fase | Tema | Estado |
|---|---|---|
| 1 | Modelo y grafo de la red | Completada |
| 2 | Base común | Completada |
| 3 | Implementación de los 3 algoritmos | Pendiente |
| 4 | Integración y validación | Pendiente |
| 5 | Complejidad teórica y diseño del experimento | Pendiente |
| 6 | Experimentación | Pendiente |
| 7 | Teoría avanzada y ampliación | Pendiente |
| 8 | Informe final | Pendiente |
| 9 | Presentación y defensa | Pendiente |

Detalle en [`docs/plan_de_trabajo.md`](docs/plan_de_trabajo.md). Lo realizado en cada fase queda registrado en [`docs/bitacora.md`](docs/bitacora.md), que se actualiza al terminar cada fase y sirve de base para el informe final.

Los algoritmos son por ahora esqueletos con su firma final: lanzan `NotImplementedError` hasta la Fase 3. El programa de consola llega en la Fase 4.

## Requisitos

Python 3.10 o superior.

```bash
python -m venv .venv
source .venv/bin/activate      # en Windows: .venv\Scripts\activate
pip install -r requirements.txt
python -m pytest
```

Resultado esperado en la Fase 2: todas las pruebas pasan, y las que ejercitan los algoritmos figuran como `xfailed` (fallo esperado hasta la Fase 3).

## Estructura

```
grafos/
  grafo.py               clase Grafo (lista de adyacencia, conversión a matriz)
  datos_santa_cruz.py    las 15 provincias y 17 aristas de la red
  errores.py             PesoNegativoError, CicloNegativoError
  generador.py           generador de grafos sintéticos (esqueleto, Fase 5)
  algoritmos/
    dijkstra.py
    bellman_ford.py
    floyd_warshall.py
tests/
  casos_conocidos.py     casos con respuesta conocida, compartidos por los 3 algoritmos
  oraculo.py             búsqueda exhaustiva independiente para verificar las respuestas
  test_*.py
docs/
  informe/informe.md     informe técnico (esqueleto y sección de modelado)
  plan_de_trabajo.md
  bitacora.md            registro de lo hecho en cada fase (fuente del informe)
  Proyecto_Final-Algoritmos_y_Complejidad.docx   enunciado
```

## Interfaz común

Los tres algoritmos tienen la misma firma:

```python
algoritmo(grafo: Grafo, origen: int, destino: int) -> tuple[float, list[int]]
```

| Situación | Resultado |
|---|---|
| Caso normal | `(distancia_km, [origen, ..., destino])` |
| `origen == destino` | `(0, [origen])` |
| Sin conexión | `(math.inf, [])` |
| Nodo inválido | `ValueError` |
| Dijkstra con pesos negativos | `PesoNegativoError` |
| Ciclo negativo que afecta al par (Bellman-Ford, Floyd-Warshall) | `CicloNegativoError` |

Los nodos son enteros de 0 a 14; los nombres de las capitales están en `grafos/datos_santa_cruz.py`. El detalle de entradas, salidas y casos límite está en la sección 2 del [informe](docs/informe/informe.md).
