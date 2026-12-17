# Reglas de trabajo del proyecto

Proyecto final de Algoritmos y Complejidad (rutas óptimas entre provincias de Santa Cruz). El plan completo está en `docs/plan_de_trabajo.md`.

- Claude ejecuta todas las tareas de cada fase; no hay reparto entre I1, I2 e I3.
- Se trabaja una fase a la vez. No se empieza la siguiente sin terminar la anterior y dejarla impecable: criterio de salida cumplido, `make test` en verde, documentación coherente con el código y todo subido a GitHub.
- Antes de pasar a la siguiente fase, el usuario debe aprobar el cierre de la actual.
- `docs/bitacora.md` es la bitácora del proyecto: cuenta, fase por fase, qué se hizo, qué se decidió y por qué, y con qué evidencia se verificó. Sirve como prueba y fuente para redactar el informe final. Al cerrar cada fase hay que agregar su entrada (redactada en pasado, con datos reales, indicando qué sección del informe alimenta); sin esa entrada la fase no se da por cerrada.
- Al cerrar una fase, actualizar también la tabla de estado en `docs/plan_de_trabajo.md` y en `README.md`.
- Lenguaje: C++17. El código fuente son tres archivos `.cpp`, uno por algoritmo (Dijkstra, Bellman-Ford y Floyd-Warshall), más `grafos/programa.cpp` (consola, validación y experimento, que incluye los tres); lo compartido va en cabeceras `.hpp`. Código, comentarios, documentación e informe en español.
- No inventar datos: si falta uno que solo tiene el equipo (por ejemplo, la fuente de las distancias), dejarlo señalado.

- Excepción acordada con el usuario: por falta de tiempo, las fases 3 a 8 se hicieron juntas en una sola entrega. Las reglas de trabajar por fases rigen otra vez para lo que quede (fase 9).
