# Grafos: rutas óptimas entre provincias de Santa Cruz

Proyecto final de Algoritmos y Complejidad. Encuentra el camino de menor distancia entre dos provincias del departamento de Santa Cruz (Bolivia) con tres algoritmos de caminos mínimos: **Dijkstra**, **Bellman-Ford** y **Floyd-Warshall**. Se compara su complejidad teórica con mediciones en grafos sintéticos. Está escrito en **C++17**.

La red es una versión **simplificada**: 15 nodos (capitales de provincia) y 17 aristas con distancias en km. El esquema no está a escala. Sus distancias son las rutas más cortas entre capitales en un segundo grafo de **55 municipios** y 62 aristas, con pesos estimados (no oficiales).

[![Red de 55 municipios](docs/grafo_municipios_santa_cruz.jpeg)](docs/grafo_municipios_santa_cruz.jpeg)

[![Red vial de las 15 provincias](docs/grafo_provincias_santa_cruz.png)](docs/grafo_provincias_santa_cruz.png)

## Estado

| Fase | Tema                                         | Estado     |
| ---- | -------------------------------------------- | ---------- |
| 1    | Modelo y grafo de la red                     | Completada |
| 2    | Base común                                   | Completada |
| 3    | Implementación de los 3 algoritmos           | Pendiente  |
| 4    | Integración y validación                     | Pendiente  |
| 5    | Complejidad teórica y diseño del experimento | Pendiente  |
| 6    | Experimentación                              | Pendiente  |
| 7    | Teoría avanzada y ampliación                 | Pendiente  |
| 8    | Informe final                                | Pendiente  |
| 9    | Presentación y defensa                       | Pendiente  |

Detalle en [`docs/plan_de_trabajo.md`](docs/plan_de_trabajo.md). Lo realizado en cada fase queda registrado en [`docs/bitacora.md`](docs/bitacora.md), que se actualiza al terminar cada fase y sirve de base para el informe final.

Los algoritmos son por ahora esqueletos con su firma final: lanzan `NoImplementadoError` hasta la Fase 3. El programa de consola llega en la Fase 4.

## Requisitos

Un compilador con C++17 (`g++` 9 o superior, o `clang++`) y `make`.

```
make test
```

Compila los tres ejecutables en `build/` y corre las pruebas de cada algoritmo. Resultado esperado en la Fase 2: sin fallos, y los casos que ejercitan los algoritmos figuran como `xfailed` (fallo esperado hasta la Fase 3):

```
dijkstra: 76 correctas, 23 en fallo esperado (xfailed), 0 fallos
bellman_ford: 76 correctas, 23 en fallo esperado (xfailed), 0 fallos
floyd_warshall: 76 correctas, 23 en fallo esperado (xfailed), 0 fallos
```

Sin `make` (por ejemplo, en Windows con MinGW), cada algoritmo se compila por separado desde la raíz del repositorio:

```
g++ -std=c++17 -O2 -Wall -Wextra -I. grafos/algoritmos/dijkstra.cpp -o dijkstra
./dijkstra
```

## Estructura

El código fuente son **tres archivos `.cpp`, uno por algoritmo**. Lo que comparten (el grafo, los datos, las excepciones) está en cabeceras `.hpp`.

```
grafos/
  grafo.hpp              clase Grafo (lista de adyacencia, conversión a matriz)
  datos_santa_cruz.hpp   las 15 provincias y 17 aristas de la red
  datos_municipios.hpp   los 55 municipios y 62 aristas
  errores.hpp            PesoNegativoError, CicloNegativoError, NoImplementadoError
  generador.hpp          generador de grafos sintéticos (esqueleto, Fase 5)
  algoritmos.hpp         tipos y firma común de los 3 algoritmos
  algoritmos/
    dijkstra.cpp
    bellman_ford.cpp
    floyd_warshall.cpp
tests/
  casos_conocidos.hpp    casos con respuesta conocida, compartidos por los 3 algoritmos
  oraculo.hpp            búsqueda exhaustiva independiente para verificar las respuestas
  pruebas.hpp            mini marco de pruebas y todas las pruebas
Makefile
docs/
  informe/informe.md     informe técnico (esqueleto y sección de modelado)
  plan_de_trabajo.md
  bitacora.md            registro de lo hecho en cada fase (fuente del informe)
  Proyecto_Final-Algoritmos_y_Complejidad.docx   enunciado
```

Cada `.cpp` define su algoritmo y un `main` que corre las pruebas comunes (grafo, datos, generador, interfaz) y los casos conocidos de ese algoritmo.

## Interfaz común

Los tres algoritmos tienen la misma firma (el compilador lo comprueba con `static_assert` en `tests/pruebas.hpp`):

```cpp
Resultado algoritmo(const Grafo& grafo, int origen, int destino);
// Resultado = std::pair<double, std::vector<int>>
```

| Situación                                                       | Resultado                                           |
| --------------------------------------------------------------- | --------------------------------------------------- |
| Caso normal                                                     | `{distancia_km, {origen, ..., destino}}`            |
| `origen == destino`                                             | `{0, {origen}}`                                     |
| Sin conexión                                                    | `{infinito, {}}` (`std::numeric_limits<double>::infinity()`) |
| Nodo inválido                                                   | `std::invalid_argument`                             |
| Dijkstra con pesos negativos                                    | `PesoNegativoError`                                 |
| Ciclo negativo que afecta al par (Bellman-Ford, Floyd-Warshall) | `CicloNegativoError`                                |

Los nodos son enteros de 0 a 14; los nombres de las capitales están en `grafos/datos_santa_cruz.hpp`. El detalle de entradas, salidas y casos límite está en la sección 2 del [informe](docs/informe/informe.md).
