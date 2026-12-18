# Grafos: rutas óptimas entre provincias de Santa Cruz

Proyecto final de Algoritmos y Complejidad. Encuentra el camino de menor distancia entre dos provincias del departamento de Santa Cruz (Bolivia) con tres algoritmos de caminos mínimos: **Dijkstra**, **Bellman-Ford** y **Floyd-Warshall**. Se compara su complejidad teórica con mediciones en grafos sintéticos. Está escrito en **C++17**.

> **Versión 2.** Esta carpeta es una copia completa e independiente de `Grafos_v1/` (código, pruebas, documentos e informe). Se diferencia solo en lo visual: los nodos de ambos grafos están en **orden alfabético** (en el de provincias, Ascensión de Guarayos es el 0 y Santa Cruz de la Sierra el 12); **todas las imágenes** (los dos grafos y las dos gráficas del experimento) tienen otra paleta y otro dibujo; y la **consola muestra cada algoritmo de forma distinta** (Dijkstra en cian con la ruta en cadena, Bellman-Ford en amarillo con kilómetros acumulados, Floyd-Warshall en magenta con tabla de tramos; `NO_COLOR=1` apaga los colores y `GRAFOS_COLOR=1` los fuerza). Los algoritmos, los pesos, las conexiones y las pruebas son los mismos. Las imágenes de los grafos se regeneran con `python3 docs/generar_imagenes.py` y las gráficas con `python3 docs/experimentos/graficar.py docs/experimentos`.

La red es una versión **simplificada**: 15 nodos (capitales de provincia) y 17 aristas con distancias en km. El esquema no está a escala. Sus distancias son las rutas más cortas entre capitales en un segundo grafo de **55 municipios** y 62 aristas, con pesos estimados (no oficiales).

[![Red de 55 municipios (árbol radial)](docs/grafo_municipios_santa_cruz.jpeg)](docs/grafo_municipios_santa_cruz.jpeg)

[![Red vial de las 15 provincias (circular)](docs/grafo_provincias_santa_cruz.png)](docs/grafo_provincias_santa_cruz.png)

## Estado

| Fase | Tema                                         | Estado     |
| ---- | -------------------------------------------- | ---------- |
| 1    | Modelo y grafo de la red                     | Completada |
| 2    | Base común                                   | Completada |
| 3    | Implementación de los 3 algoritmos           | Completada |
| 4    | Integración y validación                     | Completada |
| 5    | Complejidad teórica y diseño del experimento | Completada |
| 6    | Experimentación                              | Completada |
| 7    | Teoría avanzada y ampliación                 | Completada (TSP recortado) |
| 8    | Informe final                                | Completada (revisar) |
| 9    | Presentación y defensa                       | Pendiente  |

Detalle en [`docs/plan_de_trabajo.md`](docs/plan_de_trabajo.md). Lo realizado en cada fase queda registrado en [`docs/bitacora.md`](docs/bitacora.md), que se actualiza al terminar cada fase y sirve de base para el informe final.

Las fases 3 a 8 se hicieron de forma condensada en una sola entrega (ver la bitácora). El informe está en [`docs/informe/informe.md`](docs/informe/informe.md) e incluye la descripción del grafo de 55 municipios (sección 2.2.1) y de la máquina de Turing (sección 8). La máquina de Turing para JFLAP está en [`docs/maquina_turing/`](docs/maquina_turing/README.md).

> **Con Code::Blocks (Windows):** abra `Grafos.cbp` y siga [`COMO_PROBAR.md`](COMO_PROBAR.md), que explica paso a paso cómo instalar, compilar y probar todo.

## Requisitos

Un compilador con C++17 (`g++` 9 o superior, o `clang++`) y `make`.

```
make test
```

Compila todo en `build/` y corre las pruebas de cada algoritmo más la validación cruzada. Resultado esperado:

```
dijkstra: 104 correctas, 0 en fallo esperado (xfailed), 0 fallos
bellman_ford: 104 correctas, 0 en fallo esperado (xfailed), 0 fallos
floyd_warshall: 104 correctas, 0 en fallo esperado (xfailed), 0 fallos
...
VALIDACION CORRECTA: los algoritmos coinciden en todos los casos
```

## Uso

```
./build/programa                                    # consola interactiva (origen, destino, algoritmo)
./build/programa ruta "Santa Cruz de la Sierra" Montero bf       # una consulta directa (dijkstra | bf | fw)
./build/programa validar                            # validación cruzada de los 3 algoritmos
./build/programa experimento docs/experimentos      # mide tiempo y operaciones (≈ 6 s)
python3 docs/experimentos/graficar.py docs/experimentos   # gráficas (requiere matplotlib)
python3 docs/maquina_turing/maquina_turing.py verificar   # prueba la máquina de Turing contra el grafo
```

Origen y destino se dan por número (0-14), capital o provincia; en la consola interactiva se pide cada dato y se validan.

Sin `make` (por ejemplo, en Windows con MinGW), cada algoritmo se compila por separado desde la raíz del repositorio:

```
g++ -std=c++17 -O2 -Wall -Wextra -I. grafos/algoritmos/dijkstra.cpp -o dijkstra
./dijkstra
```

## Estructura

El código fuente son **tres archivos `.cpp`, uno por algoritmo**, más `grafos/programa.cpp` (consola, validación y experimento, que los incluye). Lo que comparten (el grafo, los datos, las excepciones) está en cabeceras `.hpp`.

```
grafos/
  grafo.hpp              clase Grafo (lista de adyacencia, conversión a matriz)
  datos_santa_cruz.hpp   las 15 provincias y 17 aristas de la red
  datos_municipios.hpp   los 55 municipios y 62 aristas
  errores.hpp            PesoNegativoError, CicloNegativoError, NoImplementadoError
  generador.hpp          generador de grafos sintéticos reproducibles
  algoritmos.hpp         tipos y firma común de los 3 algoritmos
  algoritmos/
    dijkstra.cpp
    bellman_ford.cpp
    floyd_warshall.cpp
  programa.cpp           consola, validación cruzada y experimento
tests/
  casos_conocidos.hpp    casos con respuesta conocida, compartidos por los 3 algoritmos
  oraculo.hpp            búsqueda exhaustiva independiente para verificar las respuestas
  pruebas.hpp            mini marco de pruebas y todas las pruebas
Makefile
docs/
  informe/informe.md     informe técnico (secciones 1 a 10)
  maquina_turing/        máquina de Turing para JFLAP (maquina_ruta.jff), cintas de ejemplo y verificador
  experimentos/          resultados.csv, resumen.md, gráficas y graficar.py
  plan_de_trabajo.md
  bitacora.md            registro de lo hecho en cada fase (fuente del informe)
  Proyecto_Final-Algoritmos_y_Complejidad.docx   enunciado
```

Cada `.cpp` de algoritmo define su algoritmo y un `main` que corre las pruebas comunes (grafo, datos, generador, interfaz), los casos conocidos y 120 grafos aleatorios contra un oráculo exhaustivo.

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
