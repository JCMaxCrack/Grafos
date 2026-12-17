# Sistema de rutas óptimas entre provincias del departamento de Santa Cruz, Bolivia

**Proyecto final integrador — Algoritmos y Complejidad**

> Extensión objetivo del informe final: 5 a 8 páginas. Estado de cada sección al pie de este índice.

| # | Sección | Rúbrica | Fase | Estado |
|---|---|---|---|---|
| 1 | Introducción | Informe (5) | 8 | Pendiente |
| 2 | Planteamiento y modelado del problema | Modelado (10) | 2 | **Escrita** |
| 3 | Algoritmos y pseudocódigo | Diseño (15) | 3-4 | Pendiente |
| 4 | Implementación y correctitud | Implementación (20) | 3-4 | Pendiente |
| 5 | Complejidad temporal y espacial | Complejidad (20) | 5 | Pendiente |
| 6 | Experimentación | Experimentación (15) | 6 | Pendiente |
| 7 | P, NP y reducciones polinomiales | P/NP y computabilidad (10) | 7 | Pendiente |
| 8 | Máquinas de Turing y computabilidad | P/NP y computabilidad (10) | 7 | Pendiente |
| 9 | Ampliación: TSP recursivo (opcional) | — | 7 | Pendiente |
| 10 | Conclusiones y limitaciones | Informe (5) | 8 | Pendiente |

---

## 1. Introducción

_Se redacta en la Fase 8, cuando ya existen resultados que resumir._

---

## 2. Planteamiento y modelado del problema

### 2.1 Descripción del problema

Dadas una provincia de origen y una de destino del departamento de Santa Cruz, el sistema debe encontrar una ruta de menor distancia entre ambas, y mostrar la secuencia de provincias que la forman y la distancia total en kilómetros. Si no existe ninguna ruta, debe informarlo.

Se formula como un problema de **camino mínimo en un grafo ponderado**: la red vial se representa con un grafo y se busca, entre todos los caminos del origen al destino, uno cuya suma de pesos sea mínima.

### 2.2 Datos y su origen

La red es **simplificada**: no reproduce el mapa vial completo, sino 15 nodos y 17 conexiones directas entre capitales de provincia, con distancias en kilómetros. El esquema no está a escala (ver Figura 1). Los grafos sintéticos que se usarán en la experimentación (sección 6) son **datos de prueba**, no una red vial real, y se identificarán como tales.

Las distancias salen de un segundo grafo de 55 municipios y 62 aristas (`grafos/datos_municipios.hpp`, Figura 2): cada arista provincial es la ruta más corta entre ambas capitales en ese grafo. Los pesos municipales son **estimaciones** (línea recta entre coordenadas aproximadas × 1,25, salvo 4 aristas del grafo de provincias anterior), no distancias viales oficiales. No se incluye Charagua Iyambae (autonomía indígena).

![Figura 2. Red simplificada de 55 municipios](../grafo_municipios_santa_cruz.jpeg)

![Figura 1. Red vial simplificada de las 15 provincias de Santa Cruz](../grafo_provincias_santa_cruz.png)

**Nodos** (capital de cada provincia):

| Nodo | Capital | Provincia |
|---:|---|---|
| 0 | Santa Cruz de la Sierra | Andrés Ibáñez |
| 1 | Warnes | Warnes |
| 2 | San Ignacio de Velasco | Velasco |
| 3 | Buena Vista | Ichilo |
| 4 | San José de Chiquitos | Chiquitos |
| 5 | Portachuelo | Sara |
| 6 | Lagunillas | Cordillera |
| 7 | Vallegrande | Vallegrande |
| 8 | Samaipata | Florida |
| 9 | Montero | Obispo Santistevan |
| 10 | Concepción | Ñuflo de Chávez |
| 11 | San Matías | Ángel Sandoval |
| 12 | Comarapa | Caballero |
| 13 | Puerto Suárez | Germán Busch |
| 14 | Ascensión de Guarayos | Guarayos |

**Aristas** (conexión vial directa, en kilómetros):

| Arista | Conexión | km |
|---|---|---:|
| 0 – 1 | Santa Cruz de la Sierra – Warnes | 30 |
| 0 – 2 | Santa Cruz de la Sierra – San Ignacio de Velasco | 475 |
| 0 – 4 | Santa Cruz de la Sierra – San José de Chiquitos | 330 |
| 0 – 5 | Santa Cruz de la Sierra – Portachuelo | 71 |
| 0 – 6 | Santa Cruz de la Sierra – Lagunillas | 279 |
| 0 – 8 | Santa Cruz de la Sierra – Samaipata | 110 |
| 0 – 10 | Santa Cruz de la Sierra – Concepción | 329 |
| 0 – 14 | Santa Cruz de la Sierra – Ascensión de Guarayos | 333 |
| 1 – 9 | Warnes – Montero | 22 |
| 2 – 4 | San Ignacio de Velasco – San José de Chiquitos | 216 |
| 2 – 10 | San Ignacio de Velasco – Concepción | 146 |
| 2 – 11 | San Ignacio de Velasco – San Matías | 341 |
| 3 – 5 | Buena Vista – Portachuelo | 31 |
| 4 – 13 | San José de Chiquitos – Puerto Suárez | 420 |
| 5 – 9 | Portachuelo – Montero | 19 |
| 7 – 8 | Vallegrande – Samaipata | 78 |
| 8 – 12 | Samaipata – Comarapa | 95 |

Los mismos datos están codificados en `grafos/datos_santa_cruz.hpp`, y una prueba automática (en `tests/pruebas.hpp`) comprueba que coinciden con esta tabla.

### 2.3 Formulación

Sea el grafo ponderado no dirigido **G = (V, E, w)**, donde:

- **V** = {0, 1, …, 14} es el conjunto de nodos; |V| = 15.
- **E** ⊆ V × V es el conjunto de conexiones viales; |E| = 17.
- **w : E → ℝ** asigna a cada arista su distancia en km; en la red real, w(e) > 0 para toda arista.

Un **camino** de s a t es una secuencia de nodos s = v₀, v₁, …, vₖ = t con (vᵢ, vᵢ₊₁) ∈ E. Su longitud es la suma de los pesos de sus aristas. La **distancia** δ(s, t) es la menor longitud entre todos los caminos de s a t, y vale +∞ si no existe ninguno. El problema pide δ(s, t) y un camino que la alcance.

En los análisis de complejidad se usa **V** para la cantidad de nodos y **E** para la cantidad de aristas.

### 2.4 Entradas y salidas

Todos los algoritmos comparten la misma interfaz:

```cpp
std::pair<double, std::vector<int>> algoritmo(const Grafo& grafo, int origen, int destino);
```

| | Descripción |
|---|---|
| **Entrada 1** | `grafo`: grafo ponderado, no dirigido (red real) o dirigido (pruebas), con V nodos numerados 0 … V-1. |
| **Entrada 2** | `origen`: entero, índice de un nodo válido. |
| **Entrada 3** | `destino`: entero, índice de un nodo válido. |
| **Salida** | `{distancia, ruta}`: distancia total en km y vector de nodos desde `origen` hasta `destino`, ambos incluidos. |

### 2.5 Restricciones y supuestos

- Los nodos son enteros consecutivos desde 0. El nombre de cada capital es un dato aparte, solo para mostrar.
- No hay lazos (aristas de un nodo a sí mismo) ni aristas repetidas entre el mismo par de nodos.
- Los pesos son números finitos. En la red real son enteros positivos. Se admiten pesos negativos únicamente en grafos de prueba, para contrastar Bellman-Ford con Dijkstra.
- Representación: **lista de adyacencia**. La red es dispersa (E = 17 frente a V² = 225 pares posibles), por lo que la lista guarda 2E = 34 entradas y una matriz guardaría 225. Para Floyd-Warshall y para la comparación de memoria de la sección 5 se ofrece también la conversión a matriz de adyacencia.
- Si dos rutas empatan en distancia, cualquiera es válida. La red de provincias tiene empates (por ejemplo, Santa Cruz – Portachuelo: 71 km directa o por Warnes y Montero); los casos que comparan la ruta exacta usan solo pares sin empate.

### 2.6 Casos límite y comportamiento definido

| Caso | Resultado | Qué verifica |
|---|---|---|
| `origen == destino` | `{0, {origen}}` | Caso trivial; no debe recorrer aristas. |
| Sin conexión (nodo aislado u otra componente) | `{inf, {}}` | Informar que no hay ruta, sin fallar. |
| Nodo fuera de rango | `std::invalid_argument` | Validación de entradas. |
| Grafo de un solo nodo | `{0, {0}}` | Tamaño mínimo. |
| La arista directa no es el mejor camino (grafo de prueba en triángulo) | La ruta de menor distancia, no la de menos aristas | El objetivo es la distancia, no la cantidad de saltos. |
| Grafo dirigido, destino solo alcanzable "hacia atrás" | `{inf, {}}` | Respeta el sentido de las aristas. |
| Peso negativo y Dijkstra | `PesoNegativoError` | Dijkstra solo es correcto con pesos no negativos. |
| Peso negativo sin ciclo negativo, con Bellman-Ford o Floyd-Warshall | Distancia correcta | Estos algoritmos sí admiten pesos negativos. |
| Ciclo negativo que afecta al par origen-destino | `CicloNegativoError` | Sin mínimo: cada vuelta al ciclo reduce la distancia. |
| Ciclo negativo que el origen no puede alcanzar | Distancia normal | No afecta a ese par. |
| Arista negativa en un grafo no dirigido | `CicloNegativoError` | Ir y volver por ella forma un ciclo negativo. |

Estos casos se verifican con las pruebas de `tests/casos_conocidos.hpp`, cuyas respuestas se contrastaron con una búsqueda exhaustiva independiente.

### 2.7 Relación con el temario

Este apartado corresponde al **diseño y formulación de problemas computacionales**: se identifican entradas, salidas, restricciones y casos límite, y se elige una estructura de datos adecuada a las características de la instancia (dispersa y pequeña).

---

## 3. Algoritmos y pseudocódigo

_Fases 3 y 4._

## 4. Implementación y correctitud

_Fases 3 y 4._

## 5. Complejidad temporal y espacial

_Fase 5._

## 6. Experimentación

_Fase 6._

## 7. P, NP y reducciones polinomiales

_Fase 7._

## 8. Máquinas de Turing y computabilidad

_Fase 7._

## 9. Ampliación: TSP recursivo (opcional)

_Fase 7. Es lo primero que se recorta si hay atraso._

## 10. Conclusiones y limitaciones

_Fase 8. Debe aclarar que la red es una versión simplificada._

## Referencias

_Se completan en la Fase 8._
