# Grafos: dos versiones del proyecto

El repositorio contiene dos copias completas e independientes del proyecto final de Algoritmos y Complejidad (rutas óptimas entre provincias de Santa Cruz con Dijkstra, Bellman-Ford y Floyd-Warshall). Cada carpeta se puede separar y usar sola: tiene su propio código, pruebas, `Makefile`, documentos e informe.

| Carpeta | Contenido |
| --- | --- |
| [`Grafos_v1/`](Grafos_v1/) | Versión original. |
| [`Grafos_v2/`](Grafos_v2/) | Misma versión con los nodos de los grafos en orden alfabético, todas las imágenes con otra paleta y dibujo (grafos y gráficas) y otra presentación de cada algoritmo en la consola. |

Para usar una: `cd Grafos_v1` (o `Grafos_v2`) y `make test`.

Cada carpeta incluye el informe completo (`docs/informe/informe.md`, con el grafo de 55 municipios en la sección 2.2.1) y una máquina de Turing para JFLAP (`docs/maquina_turing/maquina_ruta.jff`).

Para probar con Code::Blocks en Windows, abra `Grafos_v1/Grafos.cbp` (o `Grafos_v2/Grafos.cbp`) y siga `COMO_PROBAR.md` de esa carpeta.
