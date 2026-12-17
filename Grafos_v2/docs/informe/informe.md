# Sistema de rutas óptimas entre provincias del departamento de Santa Cruz, Bolivia

**Proyecto final integrador — Algoritmos y Complejidad**

> Extensión objetivo del informe final: 5 a 8 páginas.

| # | Sección | Rúbrica | Fase | Estado |
|---|---|---|---|---|
| 1 | Introducción | Informe (5) | 8 | **Escrita** |
| 2 | Planteamiento y modelado del problema | Modelado (10) | 2 | **Escrita** |
| 3 | Algoritmos y pseudocódigo | Diseño (15) | 3-4 | **Escrita** |
| 4 | Implementación y correctitud | Implementación (20) | 3-4 | **Escrita** |
| 5 | Complejidad temporal y espacial | Complejidad (20) | 5 | **Escrita** |
| 6 | Experimentación | Experimentación (15) | 6 | **Escrita** |
| 7 | P, NP y reducciones polinomiales | P/NP y computabilidad (10) | 7 | **Escrita** |
| 8 | Máquinas de Turing y computabilidad | P/NP y computabilidad (10) | 7 | **Escrita** |
| 9 | Ampliación: TSP recursivo (opcional) | — | 7 | No realizada (recortada) |
| 10 | Conclusiones y limitaciones | Informe (5) | 8 | **Escrita** |

---

## 1. Introducción

Encontrar la ruta más corta entre dos puntos de una red vial es un problema clásico de optimización. Este trabajo lo resuelve para las 15 provincias del departamento de Santa Cruz (Bolivia) con tres algoritmos de caminos mínimos —**Dijkstra**, **Bellman-Ford** y **Floyd-Warshall**—, los compara en teoría (complejidad temporal y espacial) y en la práctica (mediciones sobre grafos sintéticos), y los sitúa en el marco de la teoría de la computación (P, NP y máquinas de Turing).

La red es una versión simplificada: 15 capitales de provincia y 17 conexiones cuyas distancias provienen de un grafo de 55 municipios con pesos estimados, no oficiales. El código está en C++17 y todas las cifras de este informe salen de la ejecución real del repositorio (`make test`, `programa validar`, `programa experimento`).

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

**Nodos** (capital de cada provincia, numerados en orden alfabético):

| Nodo | Capital | Provincia |
|---:|---|---|
| 0 | Ascensión de Guarayos | Guarayos |
| 1 | Buena Vista | Ichilo |
| 2 | Comarapa | Caballero |
| 3 | Concepción | Ñuflo de Chávez |
| 4 | Lagunillas | Cordillera |
| 5 | Montero | Obispo Santistevan |
| 6 | Portachuelo | Sara |
| 7 | Puerto Suárez | Germán Busch |
| 8 | Samaipata | Florida |
| 9 | San Ignacio de Velasco | Velasco |
| 10 | San José de Chiquitos | Chiquitos |
| 11 | San Matías | Ángel Sandoval |
| 12 | Santa Cruz de la Sierra | Andrés Ibáñez |
| 13 | Vallegrande | Vallegrande |
| 14 | Warnes | Warnes |

**Aristas** (conexión vial directa, en kilómetros):

| Arista | Conexión | km |
|---|---|---:|
| 0 – 12 | Ascensión de Guarayos – Santa Cruz de la Sierra | 333 |
| 1 – 6 | Buena Vista – Portachuelo | 31 |
| 2 – 8 | Comarapa – Samaipata | 95 |
| 3 – 9 | Concepción – San Ignacio de Velasco | 146 |
| 3 – 12 | Concepción – Santa Cruz de la Sierra | 329 |
| 4 – 12 | Lagunillas – Santa Cruz de la Sierra | 279 |
| 5 – 6 | Montero – Portachuelo | 19 |
| 5 – 14 | Montero – Warnes | 22 |
| 6 – 12 | Portachuelo – Santa Cruz de la Sierra | 71 |
| 7 – 10 | Puerto Suárez – San José de Chiquitos | 420 |
| 8 – 12 | Samaipata – Santa Cruz de la Sierra | 110 |
| 8 – 13 | Samaipata – Vallegrande | 78 |
| 9 – 10 | San Ignacio de Velasco – San José de Chiquitos | 216 |
| 9 – 11 | San Ignacio de Velasco – San Matías | 341 |
| 9 – 12 | San Ignacio de Velasco – Santa Cruz de la Sierra | 475 |
| 10 – 12 | San José de Chiquitos – Santa Cruz de la Sierra | 330 |
| 12 – 14 | Santa Cruz de la Sierra – Warnes | 30 |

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

Los tres reciben el grafo, un origen y un destino y devuelven `{distancia, ruta}` (sección 2.4). Sea V el número de vértices y E el de aristas.

### 3.1 Dijkstra

Idea: se fija, de menor a mayor distancia, el vértice más cercano al origen aún no fijado y se relajan sus aristas. Exige pesos no negativos.

```
DIJKSTRA(G, s, t):
    si G tiene alguna arista con peso < 0: error
    dist[v] ← ∞ para todo v;  dist[s] ← 0;  padre[v] ← nulo
    cola ← montículo mínimo con (0, s)
    mientras cola no esté vacía:
        (d, u) ← extraer mínimo
        si d > dist[u]: continuar            // entrada desactualizada
        si u = t: terminar                   // el destino ya está fijado
        para cada (v, w) vecino de u:
            si d + w < dist[v]:
                dist[v] ← d + w;  padre[v] ← u;  insertar (dist[v], v)
    si dist[t] = ∞: devolver (∞, [])
    devolver (dist[t], ruta reconstruida con padre)
```

### 3.2 Bellman-Ford

Idea: relajar todas las aristas V − 1 veces; un camino mínimo simple tiene a lo sumo V − 1 aristas. Si la pasada V aún mejora algo, hay un ciclo negativo.

```
BELLMAN-FORD(G, s, t):
    dist[v] ← ∞;  dist[s] ← 0
    repetir V − 1 veces (o hasta que una pasada no cambie nada):
        para cada arista (u, v, w): relajar(u → v)   // y (v → u) si no es dirigido
    si la pasada sigue cambiando:                    // ciclo negativo alcanzable
        marcar los vértices que aún mejoran y todo lo alcanzable desde ellos
        si t está marcado: error (ciclo negativo)
    si dist[t] = ∞: devolver (∞, [])
    devolver (dist[t], ruta con padre)
```

Una arista negativa en un grafo no dirigido es ya un ciclo negativo (ir y volver).

### 3.3 Floyd-Warshall

Idea (programación dinámica): d_k[i][j] es la menor distancia de i a j usando solo los vértices 0..k−1 como intermedios. Calcula todos los pares.

```
FLOYD-WARSHALL(G, s, t):
    d ← matriz de adyacencia (0 en la diagonal, ∞ sin arista);  sig[i][j] ← j si hay arista
    para k de 0 a V−1:
        para i de 0 a V−1:
            para j de 0 a V−1:
                si d[i][k] + d[k][j] < d[i][j]:
                    d[i][j] ← d[i][k] + d[k][j];  sig[i][j] ← sig[i][k]
    si existe k con d[k][k] < 0, alcanzable desde s y que llega a t: error
    si d[s][t] = ∞: devolver (∞, [])
    devolver (d[s][t], ruta siguiendo sig desde s hasta t)
```

Como la interfaz es de un solo par, Floyd-Warshall calcula todos los pares y devuelve el pedido: por eso en la comparación se separan los costos de "un origen" y de "todos los pares" (sección 6).

---

## 4. Implementación y correctitud

**Implementación.** Tres archivos `.cpp` (`grafos/algoritmos/`), uno por algoritmo, con la misma firma y las cabeceras compartidas `grafo.hpp` (lista de adyacencia), `errores.hpp` y `generador.hpp`. `grafos/programa.cpp` agrega la consola, la validación cruzada y el experimento. Se compila con `-Wall -Wextra -Wpedantic` sin advertencias.

**Por qué son correctos (resumen).**
- *Dijkstra*: invariante: cuando un vértice sale de la cola con distancia d, d es su distancia mínima; vale porque los pesos son ≥ 0 y cualquier otro camino al vértice pasa por uno aún sin fijar, de distancia ≥ d. Con un peso negativo el invariante falla, por eso se rechaza la entrada.
- *Bellman-Ford*: tras la pasada i, dist[v] ≤ la menor longitud de un camino al vértice v con a lo sumo i aristas (inducción en i). Sin ciclos negativos los caminos mínimos son simples (≤ V−1 aristas), así que V−1 pasadas bastan; si la pasada V aún mejora, existe un ciclo negativo.
- *Floyd-Warshall*: inducción en k sobre d_k[i][j]: el mejor camino con intermedios en {0..k} o bien no usa k (d_{k−1}[i][j]) o bien pasa por k una vez (d_{k−1}[i][k] + d_{k−1}[k][j]). Un ciclo negativo hace d[k][k] < 0.

**Verificación ejecutada** (`make test`):

| Prueba | Resultado |
|---|---|
| Pruebas por algoritmo (grafo, datos, generador, 23 casos con respuesta conocida, 120 grafos aleatorios contra un oráculo exhaustivo independiente) | 104 correctas, 0 fallos, en cada uno de los 3 |
| Validación cruzada, provincias 15×15 | 225 pares, 0 discrepancias |
| Validación cruzada, municipios 55×55 | 3025 pares, 0 discrepancias |
| 200 grafos aleatorios (dirigidos y no dirigidos), los 3 algoritmos, distancia y ruta válida | 66 276 pares, 0 discrepancias |
| Pesos negativos, 200 grafos dirigidos, Bellman-Ford contra Floyd-Warshall | 16 652 pares (12 069 con ciclo negativo detectado), 0 discrepancias |

Además de la distancia se comprueba que la ruta devuelta existe en el grafo y que sus pesos suman exactamente la distancia. Casos límite cubiertos: origen = destino (0 km), sin conexión (∞), nodos inválidos, pesos negativos (Dijkstra los rechaza) y ciclos negativos (Bellman-Ford y Floyd-Warshall los detectan solo si afectan al par pedido).

---

## 5. Complejidad temporal y espacial

V = vértices, E = aristas. Todas las cotas son para la implementación del repositorio (lista de adyacencia).

| Algoritmo | Tiempo, peor caso | Tiempo, mejor caso | Memoria adicional |
|---|---|---|---|
| Dijkstra (montículo binario) | O((V + E) log V) | Ω(1) (origen = destino); en general Ω(V) si recorre el grafo | O(V + E)* |
| Bellman-Ford | O(V·E) | Ω(E) (una pasada sin cambios con corte anticipado) | O(V) (+ copia de las aristas, O(E)) |
| Floyd-Warshall | Θ(V³) | Θ(V³) (no depende de los datos) | Θ(V²) (distancias + siguiente) |

\* La cola con entradas repetidas puede llegar a E elementos; como log E ≤ 2 log V, el tiempo sigue siendo O((V + E) log V).

**Lista frente a matriz de adyacencia.** La lista ocupa Θ(V + E) y la matriz Θ(V²); en la red real (15 nodos, 17 aristas) la lista guarda 34 entradas y la matriz 225. Con matriz, Dijkstra pasa a O(V²) (cola como arreglo) y Bellman-Ford a O(V³), porque recorrer las aristas obliga a mirar V² celdas. Floyd-Warshall usa la matriz por naturaleza.

**Comparación justa.** Dijkstra y Bellman-Ford resuelven un origen; Floyd-Warshall, todos los pares. Para todos los pares, Dijkstra repetido V veces cuesta O(V(V + E) log V): en grafos dispersos (E ≈ V) es O(V² log V), asintóticamente mejor que V³; en grafos densos (E ≈ V²) se igualan salvo el factor log V. Bellman-Ford repetido sería O(V²·E), el peor de los tres.

**Floyd-Warshall a gran escala.** Con V = 5000 son V³ = 1,25·10¹¹ operaciones y matrices de 25 millones de entradas (200 MB de `double`, más 100 MB de la matriz de siguientes): posible en C++ pero de varios minutos. Se decidió no medirlo (ver 6.1).

---

## 6. Experimentación

### 6.1 Protocolo

- **Datos:** grafos **sintéticos** (no son una red vial real), generados por `generar_grafo`: conexos, pesos enteros en [1, 100], reproducibles (generador SplitMix64 propio, misma semilla → mismo grafo en cualquier compilador). Semilla = 100·V + repetición.
- **Tamaños:** V = 50, 100, 200, 400, 800 y 1600 (este solo en grafos dispersos).
- **Densidad:** *dispersa* (grado medio 6, E ≈ 3V) y *densa* (25 % de las aristas posibles).
- **Repeticiones:** 5 por tamaño (grafo y par origen-destino distintos), se reporta la **mediana**.
- **Se mide:** tiempo (reloj `steady_clock`, `-O2`) y operaciones elementales (intentos de relajación en Dijkstra y Bellman-Ford; V² por cada k en Floyd-Warshall). Se comprueba además que los tres den la misma distancia: 0 discrepancias.
- **Límite:** Floyd-Warshall se mide hasta V = 800 (402 ms dispersa, 601 ms densa); por Θ(V³), V = 1600 costaría ≈ 8 veces más y V = 5000 varios minutos, así que se omiten.
- **Reproducir:** `make && ./build/programa experimento docs/experimentos > docs/experimentos/resumen.md && python3 docs/experimentos/graficar.py docs/experimentos`. Datos crudos en `docs/experimentos/resultados.csv`.

### 6.2 Resultados (medianas, un par origen-destino)

| Tipo | V | Dijkstra (ms) | Bellman-Ford (ms) | Floyd-Warshall (ms) | Ops. Dijkstra | Ops. Bellman-Ford | Ops. Floyd-Warshall |
|---|---|---|---|---|---|---|---|
| dispersa | 100 | 0,013 | 0,016 | 1,189 | 350 | 4 200 | 1 000 000 |
| dispersa | 400 | 0,037 | 0,061 | 53,1 | 406 | 21 600 | 64 000 000 |
| dispersa | 800 | 0,147 | 0,139 | 402,8 | 3 875 | 48 000 | 512 000 000 |
| dispersa | 1600 | 0,368 | 0,266 | — | 7 376 | 96 000 | — |
| densa | 100 | 0,036 | 0,034 | 1,700 | 1 406 | 12 380 | 1 000 000 |
| densa | 400 | 0,654 | 0,537 | 83,3 | 26 560 | 239 400 | 64 000 000 |
| densa | 800 | 3,009 | 2,515 | 601,0 | 128 868 | 958 800 | 512 000 000 |

Tabla completa en `docs/experimentos/resumen.md`.

![Tiempos](../experimentos/grafica_tiempos.png)

![Operaciones](../experimentos/grafica_operaciones.png)

### 6.3 Interpretación

- **Floyd-Warshall coincide exactamente con la teoría:** las operaciones valen V³ (100³ = 10⁶; 800³ = 5,12·10⁸) y al duplicar V el tiempo se multiplica por ≈ 7-8. En escala log-log es una recta de pendiente 3.
- **Dijkstra y Bellman-Ford son órdenes de magnitud más rápidos para un par**, pero no es una comparación equivalente: Floyd-Warshall responde los V² pares. Aun así, Dijkstra repetido V veces en el grafo disperso de 800 nodos costaría ≈ 800 × 0,147 ms ≈ 118 ms, frente a 403 ms de Floyd-Warshall: coincide con la predicción de que, en grafos dispersos, V ejecuciones de Dijkstra superan a V³. (Es una estimación con la mediana de un par.)
- **Bellman-Ford se comportó mucho mejor que su peor caso V·E.** Con corte anticipado, en estos grafos aleatorios converge en unas 10 pasadas (≈ 10 · 2E operaciones: crece linealmente con E, no con V·E). El peor caso V·E exige grafos construidos a propósito (caminos mínimos de V − 1 aristas); no se midió.
- **Dijkstra: el coste depende del par.** Las operaciones no crecen de forma regular (p. ej. 869 con V = 200 y 406 con V = 400) porque el algoritmo se detiene al fijar el destino: un destino cercano al origen explora poco. El crecimiento general sí es casi lineal en el grafo disperso y mayor en el denso, como predice O((V + E) log V). Al ser un solo par por tamaño y 5 repeticiones, la dispersión es grande.
- **Dijkstra y Bellman-Ford, en tiempo, quedan parejos** (a veces gana uno, a veces el otro): con corte anticipado y pocas pasadas, el recorrido secuencial de un arreglo de aristas de Bellman-Ford compensa la cola de prioridad de Dijkstra.

Lo que **no** coincide con la expectativa ingenua es la ventaja de Dijkstra sobre Bellman-Ford; se explica por lo anterior y no contradice las cotas teóricas, que son de peor caso.

---

## 7. P, NP y reducciones polinomiales

**Clases.** **P** es el conjunto de problemas de decisión que una máquina de Turing determinista resuelve en tiempo polinomial; **NP**, los que una máquina no determinista resuelve en tiempo polinomial o, de forma equivalente, aquellos cuya solución se *verifica* en tiempo polinomial. P ⊆ NP; si P = NP sigue abierto. Un problema es **NP-completo** si está en NP y todo problema de NP se reduce a él en tiempo polinomial (A ≤ₚ B).

**Camino mínimo está en P.** La versión de decisión —«¿existe un camino de s a t de longitud ≤ k?»— se resuelve con Dijkstra en O((V + E) log V) (o con Bellman-Ford en O(V·E) si hay pesos negativos): ambos son polinomiales en el tamaño de la entrada. Con pesos negativos y ciclos negativos conviene cuidado: pedir el camino mínimo *simple* (sin repetir vértices) sí es NP-difícil, y por eso los algoritmos del proyecto definen el resultado como error cuando un ciclo negativo afecta al par.

**El problema del viajante (TSP) es NP-completo.** Versión de decisión: dadas las distancias entre n ciudades y un valor k, ¿existe un recorrido que visite cada ciudad una vez y vuelva al inicio con longitud ≤ k? Está en NP: un recorrido propuesto se verifica sumando n distancias. Es NP-difícil por reducción desde **CICLO HAMILTONIANO** (NP-completo):

1. Dado un grafo G = (V, E) con n vértices, se construye un TSP con las mismas n ciudades y distancia 1 entre ciudades unidas por una arista de G y 2 en los demás pares.
2. Se toma k = n.
3. G tiene un ciclo hamiltoniano ⇔ existe un recorrido de longitud ≤ n (solo es posible usando n aristas de distancia 1).

La construcción tarda O(n²), es polinomial, luego CICLO HAMILTONIANO ≤ₚ TSP.

**Relación con el proyecto.** Ir de una provincia a otra por la ruta más corta es tratable (P); visitar *todas* las provincias en el menor recorrido es TSP. Con 15 capitales hay 14!/2 ≈ 4,4·10¹⁰ recorridos distintos: por eso no se resuelve probando todos y se necesitan heurísticas o programación dinámica exponencial (Held-Karp, O(n²·2ⁿ)).

---

## 8. Máquinas de Turing y computabilidad

**Máquina de Turing.** Una máquina de Turing determinista es una tupla (Q, Σ, Γ, δ, q₀, q_acepta, q_rechaza): estados, alfabeto de entrada, alfabeto de cinta, función de transición δ(q, a) = (q′, b, mov) con mov ∈ {izquierda, derecha}, y estados inicial, de aceptación y de rechazo. Lee y escribe una cinta infinita con una cabeza. La **tesis de Church-Turing** afirma que todo lo calculable mediante un algoritmo se calcula con una máquina de Turing.

**Camino mínimo es computable y decidible.** La versión de decisión («¿hay un camino de longitud ≤ k?») la decide una máquina de Turing que codifica el grafo en la cinta y simula cualquiera de los tres algoritmos; siempre se detiene, porque cada uno hace un número finito de pasos (V − 1 pasadas, V iteraciones de k, o V extracciones de la cola). Una simulación en una máquina de Turing cuesta a lo sumo un factor polinomial extra, así que la pertenencia a P no depende del modelo (tesis de Church-Turing extendida).

**Contraste: un problema indecidible.** El **problema de la parada** (¿se detiene la máquina M con la entrada w?) es indecidible: si existiera una máquina H que lo decidiera, se construiría D que, con entrada ⟨M⟩, ejecuta H(⟨M⟩, ⟨M⟩) y hace lo contrario de lo que H responde; D(⟨D⟩) llevaría a contradicción. Moraleja para el proyecto: hay problemas sin algoritmo (parada), problemas con algoritmo pero ineficientes, a falta de uno polinomial conocido (TSP, NP-completo) y problemas con algoritmo eficiente (caminos mínimos, en P). Los pesos negativos ilustran el límite fino: Dijkstra no es correcto con ellos, pero Bellman-Ford sí, a costa de pasar de O((V + E) log V) a O(V·E).

---

## 9. Ampliación

_No realizada._ Por falta de tiempo se recortó el TSP recursivo contra vecino más cercano, que el plan marcaba como lo primero a recortar. La sección 7 explica el problema y su dificultad, pero no hay código ni mediciones de TSP en el repositorio.

---

## 10. Conclusiones y limitaciones

**Conclusiones.**
- Los tres algoritmos están implementados, y coinciden en distancia en todos los pares probados (provincias, municipios, miles de grafos aleatorios), con rutas válidas y casos límite cubiertos.
- La complejidad teórica se confirma en Floyd-Warshall (V³ exacto) y se aprecia en Dijkstra; Bellman-Ford rinde mejor que su peor caso en grafos aleatorios.
- Elegir algoritmo depende del problema: un par de nodos y pesos no negativos → Dijkstra; pesos negativos o detección de ciclos negativos → Bellman-Ford; todos los pares en un grafo pequeño → Floyd-Warshall.

**Limitaciones.**
- La red es una **versión simplificada**: 15 capitales y 17 conexiones, esquema no a escala. Las distancias provienen del grafo de 55 municipios, cuyos pesos son **estimaciones, no oficiales**; falta documentar su fuente (pendiente del equipo).
- Los experimentos usan grafos sintéticos, una sola máquina, un par origen-destino por repetición y 5 repeticiones; los tiempos absolutos dependen del equipo. No se midió el peor caso de Bellman-Ford ni la memoria (solo teórica), y Floyd-Warshall se midió hasta V = 800.
- No se implementó el TSP (sección 9) ni se preparó la presentación; la defensa oral es individual y no la puede hacer el programa.

---

## Referencias

- Cormen, Leiserson, Rivest y Stein. *Introduction to Algorithms* (capítulos de caminos mínimos y NP-completitud).
- Sipser, M. *Introduction to the Theory of Computation* (máquinas de Turing, P, NP, indecidibilidad).
- Código y datos de este repositorio: `grafos/`, `tests/`, `docs/experimentos/`.
