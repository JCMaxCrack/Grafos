# Bitácora del proyecto

Registro de lo que se hizo en cada fase, redactado como proceso realizado: qué se hizo, qué se decidió y por qué, y con qué evidencia se comprobó. Es la fuente para escribir el informe técnico final, por lo que cada entrada indica a qué sección del informe alimenta.

Se agrega una entrada al cerrar cada fase, antes de darla por terminada. Los números citados (cantidad de pruebas, distancias, tamaños) son los obtenidos en ese momento.

---

## Fase 1: Modelo y grafo de la red

**Alimenta:** informe, sección 2 (modelado).

**Qué se hizo.** Se modeló la red vial del departamento de Santa Cruz como un grafo ponderado no dirigido. Cada una de las 15 provincias se representó con un nodo, el de su capital, y cada conexión vial directa entre capitales con una arista cuyo peso es la distancia en kilómetros. El resultado es un grafo de 15 nodos y 17 aristas, dibujado en `docs/grafo_provincias_santa_cruz.png`. Santa Cruz de la Sierra es el nodo 0 y concentra 8 de las 17 aristas.

**Decisión sobre los datos.** La red es una versión simplificada: no incluye todas las carreteras, y el esquema del dibujo no está a escala. Así se identifica en el grafo y en el informe, como exige el enunciado.

**Pendiente.** Documentar la fuente de las distancias (mapa, servicio o tabla de referencia). Hasta que se confirme, el informe lo deja señalado.

---

## Fase 2: Base común

**Alimenta:** informe, sección 2 (modelado: entradas, salidas y casos límite) y base de las secciones 3 y 4.

### Objetivo

Dejar listo el terreno común para implementar los tres algoritmos: un repositorio ordenado, una interfaz idéntica para todos, casos de prueba con respuesta conocida y el esqueleto del informe.

### Qué se hizo

**1. Lenguaje.** Se revisó el enunciado, que pide desarrollar el prototipo en Python en el requisito de implementación y correctitud. Se fijó Python, no C++.

**2. Estructura del repositorio.** Se creó un paquete `grafos/` con la clase del grafo, los datos de la red, las excepciones, el generador de grafos sintéticos y una subcarpeta `algoritmos/` con un archivo por algoritmo. Las pruebas están en `tests/` y la documentación en `docs/`.

**3. El grafo.** Se implementó una clase `Grafo` con representación de lista de adyacencia, con nodos numerados de 0 a V-1. Puede ser no dirigido (la red real) o dirigido (necesario para probar pesos negativos). Ofrece conversión a matriz de adyacencia, que se usará en Floyd-Warshall y en la comparación de memoria. Los datos de las 15 provincias y 17 aristas se codificaron en `datos_santa_cruz.py`.

**4. Interfaz común.** Los tres algoritmos se declararon con la misma firma: reciben el grafo, un origen y un destino, y devuelven `(distancia, ruta)`. Se definió el comportamiento en cada situación límite:

| Situación | Resultado |
|---|---|
| Origen igual a destino | `(0, [origen])` |
| Sin conexión | `(inf, [])` |
| Nodo inválido | `ValueError` |
| Dijkstra con algún peso negativo | `PesoNegativoError` |
| Ciclo negativo que afecta al par origen-destino (Bellman-Ford, Floyd-Warshall) | `CicloNegativoError` |

Por ahora los tres son esqueletos que lanzan `NotImplementedError`.

**5. Casos de prueba con respuesta conocida.** Se definieron 23 casos compartidos por los tres algoritmos:
- 11 sobre la red real, incluidos los del plan de trabajo (Santa Cruz a Montero 52 km, Santa Cruz a San Ignacio 370 km, Concepción a San José 378 km, Puerto Suárez a San Matías 873 km y origen igual a destino).
- 3 con un nodo aislado y 5 grafos pequeños para casos límite: un solo nodo, dos componentes, un triángulo donde el desvío le gana a la arista directa, y un grafo dirigido consultado hacia adelante y hacia atrás.
- 4 con pesos negativos: una arista negativa sin ciclo, un ciclo negativo alcanzable, uno inalcanzable y una arista negativa en un grafo no dirigido.

**6. Generador sintético.** Se dejó el esqueleto de `generar_grafo(n, densidad, semilla, ...)` con su contrato provisional: misma semilla y mismos parámetros dan el mismo grafo, los pesos son enteros uniformes y el grafo resultante es conexo. Se implementará al diseñar el experimento.

**7. Informe.** Se armó el esqueleto con las diez secciones y se redactó la sección de modelado: descripción del problema, datos, formulación G = (V, E, w), entradas y salidas, restricciones y tabla de casos límite.

### Decisiones y por qué

- **Lista de adyacencia como representación principal.** La red es dispersa: 17 aristas frente a 225 pares posibles de nodos, de modo que la lista guarda 34 entradas y una matriz guardaría 225.
- **Nodos como enteros.** Simplifica los grafos sintéticos de miles de nodos. Los nombres de las capitales se guardan aparte, solo para mostrarlos.
- **Sin lazos ni aristas repetidas.** Mantiene idénticos el modelo de lista y el de matriz. Se admiten pesos negativos en la clase, y es cada algoritmo quien decide si los acepta.
- **Dijkstra rechaza pesos negativos en lugar de devolver un resultado dudoso.** Es la condición de aplicación del algoritmo y deja explícito el contraste con Bellman-Ford.
- **Una arista negativa en un grafo no dirigido cuenta como ciclo negativo**, porque ir y volver por ella reduce la distancia sin límite.

### Verificación

- Las respuestas esperadas de los 23 casos se calcularon a mano y se contrastaron con un oráculo independiente, que busca la distancia mínima enumerando todos los caminos simples. No comparte lógica con ninguno de los tres algoritmos.
- En la red real se calcularon con el oráculo los 15×15 pares: en ninguno hay empate entre rutas óptimas, por lo que cada ruta esperada es única y se puede comparar exacta.
- Se comprobó que el grafo codificado coincide arista por arista con el dibujo de la Fase 1, y que es conexo.
- Resultado de la suite: **93 pruebas correctas y 69 en fallo esperado.** Los 69 son los 23 casos por cada uno de los tres algoritmos, que fallan a propósito mientras los algoritmos sean esqueletos.
- Criterio de salida: se importó el grafo y se llamó a los tres algoritmos con la misma firma. Una prueba automática (`tests/test_interfaz.py`) lo verifica.

### Resultados que conviene citar en el informe

- **Atajo de Portachuelo.** De Santa Cruz a Portachuelo la arista directa mide 73 km, pero la ruta por Warnes y Montero mide 30 + 22 + 19 = 71 km. La arista directa nunca forma parte de una ruta óptima. Sirve para mostrar que el objetivo es la menor distancia y no la menor cantidad de aristas.
- **Par más distante de la red.** San Matías a Guarayos, 967 km, por San Ignacio y Santa Cruz.
- **Forma de la red.** Con 15 nodos y 17 aristas, el grafo es casi un árbol, con solo tres ciclos independientes.

### Pendiente

- Fuente de las distancias de la red.
- Implementar los algoritmos, que se hace en la fase siguiente.
