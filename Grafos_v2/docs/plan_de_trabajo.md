# Plan de trabajo

Proyecto final de Algoritmos y Complejidad: rutas óptimas entre las 15 provincias de Santa Cruz (Bolivia). Plazo de 13 días, en C++.

## Cómo se trabaja

- **Claude hace todas las tareas de cada fase.** Ya no hay reparto entre I1, I2 e I3: las tareas que antes se asignaban a los tres integrantes las ejecuta Claude.
- **Una fase a la vez.** No se empieza una fase hasta cerrar la anterior.
- **Una fase se cierra solo cuando está impecable:** cumple su criterio de salida, las pruebas pasan, la documentación coincide con el código, la bitácora tiene su entrada y todo está subido a GitHub.
- **Cada fase deja su entrada en la [bitácora](bitacora.md)**, redactada como se hizo: qué se hizo, decisiones, verificación y resultados. Se agrega al cerrar la fase y sirve de prueba y fuente para escribir el informe final.
- **El usuario aprueba el cierre** de cada fase antes de pasar a la siguiente.
- Donde una tarea dependa de una decisión o un dato que solo el equipo tiene (por ejemplo, la fuente de las distancias), Claude lo deja señalado y lo avisa, sin inventarlo.

> **Nota:** por falta de tiempo, las fases 3 a 8 se ejecutaron juntas en una sola entrega, sin aprobación intermedia. Ver la entrada correspondiente en la [bitácora](bitacora.md). El TSP (fase 7) se recortó y la fase 9 queda pendiente.

## Estado

| Fase | Días | Tema | Estado |
|---|---|---|---|
| 1 | 1-2 | Modelo y grafo de la red | Completada |
| 2 | 3 | Base común | **Completada** |
| 3 | 4-5 | Implementación de los 3 algoritmos | **Completada** |
| 4 | 6 | Integración y validación | **Completada** |
| 5 | 7 | Complejidad teórica y diseño del experimento | **Completada** |
| 6 | 8-9 | Experimentación | **Completada** |
| 7 | 10 | Teoría avanzada y ampliación | **Completada** (TSP recortado) |
| 8 | 11-12 | Informe final | **Completada** (pendiente de revisión del equipo) |
| 9 | 13 | Presentación y defensa | Pendiente |

---

## Fase 1: Modelo y grafo de la red (días 1-2) — Completada

Grafo ponderado no dirigido de las 15 provincias: 15 nodos (capitales de provincia) y 17 aristas con la distancia en km. Está en `docs/grafo_provincias_santa_cruz.png`. Es una red simplificada y el esquema no está a escala.

---

## Fase 2: Base común (día 3) — Completada

Claude hace:

- Crea la estructura del repositorio y define la interfaz común: cada algoritmo recibe el grafo, un origen y un destino, y devuelve `{distancia, ruta}`. El contrato completo (origen = destino, sin conexión, nodos inválidos, pesos y ciclos negativos) está en `grafos/algoritmos.hpp`.
- Define los casos de prueba con respuesta conocida (`tests/casos_conocidos.hpp`), los contrasta con una búsqueda exhaustiva independiente y deja el esqueleto del generador de grafos sintéticos (`grafos/generador.hpp`).
- Confirma el lenguaje: **C++17**. El código fuente se limita a tres archivos `.cpp`, uno por algoritmo, con lo compartido en cabeceras `.hpp`, y se compila con un `Makefile`.
- Arma el esqueleto del informe (`docs/informe/informe.md`) y escribe la sección de modelado: entradas, salidas y casos límite.

Criterio de salida: se puede incluir el grafo y llamar a una función vacía con la misma firma desde los 3 algoritmos, y el lenguaje está confirmado. **Cumplido:** `tests/pruebas.hpp` lo comprueba (la firma, al compilar; la llamada, al ejecutar).

Queda para el equipo: documentar la fuente de las distancias de la red (señalado en la sección 2.2 del informe).

---

## Fase 3: Implementación de los 3 algoritmos (días 4-5)

Claude hace:

- Pseudocódigo y código de Dijkstra.
- Pseudocódigo y código de Bellman-Ford.
- Pseudocódigo y código de Floyd-Warshall.
- Pruebas unitarias de cada algoritmo con resultados verificados a mano. Los casos ya están definidos en la Fase 2; ejemplos con el grafo actual:
  - Santa Cruz → Montero = 52 km, por Warnes.
  - Santa Cruz → Concepción = 329 km, directa.
  - Concepción → San José = 362 km, por San Ignacio.
  - Puerto Suárez → San Matías = 977 km.
  - Origen = destino = 0 km.
  - Un nodo aislado, para probar el caso sin conexión.
- Pone en `false` la constante `ALGORITMOS_SON_ESQUELETOS` de `tests/pruebas.hpp`, que deja de ser necesaria al implementar los algoritmos: los casos pasan de "fallo esperado" a pruebas normales.

Criterio de salida: las pruebas de cada algoritmo pasan por separado.

---

## Fase 4: Integración y validación (día 6)

Claude hace:

- El programa de consola. El usuario elige origen, destino y algoritmo, y se muestra la ruta y la distancia total, o un aviso si no hay conexión. Valida las entradas.
- Valida contra grafos aleatorios pequeños que los 3 algoritmos den la misma distancia.
- La validación cruzada de los 15×15 pares de provincias.
- La sección de pseudocódigo del informe.
- El README, de modo que el programa corra desde cero siguiéndolo.

Criterio de salida: los 3 coinciden en todos los pares, y el programa corre desde cero siguiendo el README. Esto cubre la rúbrica de implementación y correctitud (20 puntos).

---

## Fase 5: Complejidad teórica y diseño del experimento (día 7)

Claude hace:

- La tabla de complejidad de los 3 en tiempo y memoria (O, Ω, Θ), con V y E definidos, comparando lista y matriz de adyacencia.
- Revisa cada análisis contra el código real.
- Implementa el generador de grafos sintéticos y escribe el protocolo del experimento: tamaños, densidad, semillas fijas, número de repeticiones y qué se mide (tiempo y operaciones).
- Decide, y lo escribe en el informe:
  - Comparación justa: Dijkstra y Bellman-Ford resuelven un origen y Floyd-Warshall todos los pares, así que hay que compararlos por igual.
  - Floyd-Warshall en 5000 nodos: son Θ(V³) = 1,25·10¹¹ operaciones y una matriz de 25 millones de entradas (200 MB con `double`). En C++ es posible, pero puede tardar varios minutos. Se mide primero y se decide si se ejecuta ese tamaño o se omite.

Criterio de salida: tabla teórica revisada y protocolo escrito. Esto cubre complejidad (20 puntos).

---

## Fase 6: Experimentación (días 8-9)

Claude hace:

- Ejecuta los experimentos con el generador.
- Arma las tablas y gráficas, con escala logarítmica si hace falta.
- Escribe la interpretación: qué coincide con la teoría y qué no, y por qué.

Criterio de salida: tabla, gráfica y script reproducible (misma semilla, mismos resultados), más una interpretación escrita. Esto cubre experimentación (15 puntos).

---

## Fase 7: Teoría avanzada y ampliación (día 10)

Claude hace:

- Sección de P y NP, TSP y reducciones polinomiales.
- Sección de Máquinas de Turing y computabilidad.
- Opcional: TSP recursivo contra vecino más cercano en instancias pequeñas.

Criterio de salida: las secciones teóricas están escritas y revisadas. Esto cubre P/NP y computabilidad (10 puntos). Si van atrasados, el TSP es lo primero que se recorta.

---

## Fase 8: Informe final (días 11-12)

Claude hace:

- Une todo en un solo documento de 5 a 8 páginas, con introducción, conclusiones y limitaciones. Entre las limitaciones aclara que es una red simplificada.
- Incluye las figuras, el grafo y el README.
- Revisa el informe completo contra el código y los resultados.

Criterio de salida: informe en el rango de páginas, sin contradicciones con el código ni con los resultados.

---

## Fase 9: Presentación y defensa (día 13)

Claude hace:

- Prepara una presentación corta.
- Prepara una guía de ensayo con preguntas y respuestas posibles, por ejemplo por qué Dijkstra no funciona con pesos negativos y qué cambia si el grafo crece.

Queda para el equipo: la defensa oral es individual y no la puede hacer Claude. Cada integrante debe poder explicar cualquier parte del proyecto, no solo la suya, y los 3 deben ensayar haciéndose preguntas entre ellos.
