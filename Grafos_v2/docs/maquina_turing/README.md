# Máquina de Turing para JFLAP: distancia total de una ruta (versión 2)

Esta carpeta contiene la máquina de Turing de esta copia del proyecto.

| Archivo | Para qué sirve |
| --- | --- |
| `maquina_ruta.jff` | La máquina, lista para abrir en **JFLAP** (*File → Open*). |
| `entradas_jflap.txt` | Cintas de ejemplo, una por línea, para *Input → Multiple Run → Load Inputs*. |
| `maquina_turing.py` | Genera el `.jff`, simula la máquina y la verifica contra el grafo de esta copia. |

## Qué hace

Los algoritmos del proyecto (Dijkstra, Bellman-Ford y Floyd-Warshall) devuelven una ruta y su distancia. Esta máquina hace en una cinta el último paso: **suma los kilómetros de los tramos de la ruta**. Muestra, con el modelo más simple de cómputo, que obtener la distancia total es un procedimiento mecánico finito.

- **Entrada.** Los kilómetros de cada tramo en unario (un `1` por kilómetro), separados por `#`. Por ejemplo, 30 km y 22 km: `1`×30, `#`, `1`×22.
- **Salida.** En la cinta quedan tantos `1` como kilómetros tiene la ruta. 30 + 22 deja 52 unos.
- **Sin conexión.** Si un tramo se escribe como `x` (no existe esa carretera), la máquina se detiene en `q4`, que no es de aceptación, y **rechaza**. Equivale a que el programa informe que no hay ruta.
- **Origen igual a destino.** Cinta vacía: acepta de inmediato, con 0 km.

La máquina **no busca** la ruta más corta: eso lo hacen los algoritmos del informe (sección 3). Una máquina que lo hiciera sobre este grafo tendría cientos de estados, porque tendría que codificar el grafo y la cola de prioridad en la cinta. La sección 8 del informe explica por qué existe y por qué siempre se detiene.

## Cómo funciona

Alfabeto de la cinta: `1`, `#`, `x` y la celda en blanco (□). Estados:

- `q0` (inicial): avanza sobre los `1` hasta el primer `#`. Lo cambia por `1`, con lo que une el primer bloque con el siguiente (queda un `1` de más), y retrocede. Si llega a una celda en blanco no quedan `#`: acepta.
- `q1`: retrocede sobre los `1` hasta la celda en blanco que hay a la izquierda del bloque.
- `q2`: avanza un paso y borra el primer `1` (el sobrante), con lo que el bloque suma exactamente los dos tramos. Vuelve a `q0`.
- `q3`: acepta (estado final).
- `q4`: rechaza (estado no final, sin transiciones de salida).

| Estado | Lee | Escribe | Mueve | Estado siguiente |
| --- | --- | --- | --- | --- |
| q0 | 1 | 1 | R | q0 |
| q0 | # | 1 | L | q1 |
| q0 | x | x | S | q4 |
| q0 | □ | □ | S | q3 |
| q1 | 1 | 1 | L | q1 |
| q1 | □ | □ | R | q2 |
| q2 | 1 | □ | R | q0 |

(□ = celda en blanco; `R` derecha, `L` izquierda, `S` se queda.)

Cada `#` cuesta una pasada de ida y vuelta por el bloque, así que para k tramos y n celdas la máquina hace O(k·n) pasos y siempre se detiene, porque cada pasada elimina un `#`.

## Traza de un ejemplo pequeño: `11#111` (2 km + 3 km)

La cabeza está entre corchetes; `_` es una celda en blanco. Termina en `q3` con cinco unos.

| Paso | Estado | Cinta |
| --- | --- | --- |
| 0 | q0 | `[1]1#111` |
| 1 | q0 | `1[1]#111` |
| 2 | q0 | `11[#]111` |
| 3 | q1 | `1[1]1111` |
| 4 | q1 | `[1]11111` |
| 5 | q1 | `[_]111111` |
| 6 | q2 | `[1]11111` |
| 7 | q0 | `[1]1111` |
| 8 | q0 | `1[1]111` |
| 9 | q0 | `11[1]11` |
| 10 | q0 | `111[1]1` |
| 11 | q0 | `1111[1]` |
| 12 | q0 | `11111[_]` |
| 13 | q3 | `11111[_]` |

## Ejemplos con la numeración de esta copia

Rutas óptimas del grafo de provincias de esta copia (la numeración de los nodos es la de `grafos/datos_santa_cruz.hpp`). Las cintas de cada una están en `entradas_jflap.txt`, en este orden; la última línea es un tramo inexistente (`30#x`) y debe rechazar.

| Nodos | Ruta | Tramos (km) | Suma (km) |
| --- | --- | --- | --- |
| 12 → 14 → 5 | Santa Cruz de la Sierra → Warnes → Montero | 30 + 22 | 52 |
| 12 → 10 → 7 | Santa Cruz de la Sierra → San José de Chiquitos → Puerto Suárez | 330 + 420 | 750 |
| 2 → 8 → 13 | Comarapa → Samaipata → Vallegrande | 95 + 78 | 173 |
| 11 → 9 → 10 → 7 | San Matías → San Ignacio de Velasco → San José de Chiquitos → Puerto Suárez | 341 + 216 + 420 | 977 |

## Cómo probarla

**En JFLAP** (`jflap.jar`, versión 6.4 o posterior):

1. Abra `maquina_ruta.jff` con *File → Open*.
2. *Input → Step…* y escriba una cinta, por ejemplo `11#111`; avance con *Step*. O bien *Input → Multiple Run → Load Inputs* y elija `entradas_jflap.txt` para correr todas las cintas a la vez.
3. En la cinta final cuente los `1` (JFLAP muestra la cinta completa). Las cintas con `x` terminan rechazadas.

Las cintas del archivo son largas (hasta 750 unos). Para ver la máquina con calma conviene empezar por una pequeña como `11#111`.

**Sin JFLAP** (desde la raíz de esta copia):

```
python3 docs/maquina_turing/maquina_turing.py verificar
```

Prueba la máquina sola (307 comprobaciones, incluidas sumas aleatorias y tramos inexistentes), las 225 parejas del grafo de provincias de esta copia comparadas con Dijkstra, las 55 rutas desde Santa Cruz de la Sierra en el grafo de municipios y, si se compiló con `make build/programa`, las consultas del programa en C++ con los tres algoritmos. Termina con `TODO CORRECTO`.

`python3 docs/maquina_turing/maquina_turing.py escribir` vuelve a generar el `.jff` y las cintas.
