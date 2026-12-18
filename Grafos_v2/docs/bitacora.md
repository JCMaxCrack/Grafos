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

**1. Lenguaje.** Se fijó C++17, compilado con `g++` (o `clang++`) y un `Makefile`. Se decidió que el código fuente fueran solo tres archivos `.cpp`, uno por algoritmo, y que lo compartido (grafo, datos, excepciones, pruebas) viviera en cabeceras `.hpp`.

**2. Estructura del repositorio.** Se creó la carpeta `grafos/` con las cabeceras de la clase del grafo, los datos de la red, las excepciones y el generador de grafos sintéticos, y una subcarpeta `algoritmos/` con un `.cpp` por algoritmo. Cada `.cpp` genera su propio ejecutable de pruebas. Las pruebas están en `tests/` y la documentación en `docs/`.

**3. El grafo.** Se implementó una clase `Grafo` con representación de lista de adyacencia, con nodos numerados de 0 a V-1. Puede ser no dirigido (la red real) o dirigido (necesario para probar pesos negativos). Ofrece conversión a matriz de adyacencia, que se usará en Floyd-Warshall y en la comparación de memoria. Los datos de las 15 provincias y 17 aristas se codificaron en `datos_santa_cruz.hpp`.

**4. Interfaz común.** Los tres algoritmos se declararon con la misma firma, `Resultado algoritmo(const Grafo&, int origen, int destino)`: reciben el grafo, un origen y un destino, y devuelven `{distancia, ruta}`. La igualdad de firmas se comprueba al compilar, con `static_assert`. Se definió el comportamiento en cada situación límite:

| Situación | Resultado |
|---|---|
| Origen igual a destino | `{0, {origen}}` |
| Sin conexión | `{inf, {}}` |
| Nodo inválido | `std::invalid_argument` |
| Dijkstra con algún peso negativo | `PesoNegativoError` |
| Ciclo negativo que afecta al par origen-destino (Bellman-Ford, Floyd-Warshall) | `CicloNegativoError` |

Por ahora los tres son esqueletos que lanzan `NoImplementadoError`. `PesoNegativoError` y `CicloNegativoError` heredan de `std::invalid_argument`, para poder capturarlas de forma genérica.

**5. Casos de prueba con respuesta conocida.** Se definieron 23 casos compartidos por los tres algoritmos:
- 11 sobre la red real, incluidos los del plan de trabajo (Santa Cruz a Montero 52 km, Santa Cruz a San Ignacio 370 km, Concepción a San José 378 km, Puerto Suárez a San Matías 873 km y origen igual a destino).
- 3 con un nodo aislado y 5 grafos pequeños para casos límite: un solo nodo, dos componentes, un triángulo donde el desvío le gana a la arista directa, y un grafo dirigido consultado hacia adelante y hacia atrás.
- 4 con pesos negativos: una arista negativa sin ciclo, un ciclo negativo alcanzable, uno inalcanzable y una arista negativa en un grafo no dirigido.

**6. Generador sintético.** Se dejó el esqueleto de `generar_grafo(n, densidad, semilla, ...)` en `generador.hpp` con su contrato provisional: misma semilla y mismos parámetros dan el mismo grafo, los pesos son enteros uniformes y el grafo resultante es conexo. Se implementará al diseñar el experimento.

**7. Informe.** Se armó el esqueleto con las diez secciones y se redactó la sección de modelado: descripción del problema, datos, formulación G = (V, E, w), entradas y salidas, restricciones y tabla de casos límite.

### Decisiones y por qué

- **Lista de adyacencia como representación principal.** La red es dispersa: 17 aristas frente a 225 pares posibles de nodos, de modo que la lista guarda 34 entradas y una matriz guardaría 225.
- **Nodos como enteros.** Simplifica los grafos sintéticos de miles de nodos. Los nombres de las capitales se guardan aparte, solo para mostrarlos.
- **Tres `.cpp`, uno por algoritmo.** Cada archivo define su algoritmo y un `main` que corre las pruebas comunes y los casos conocidos de ese algoritmo, de modo que cada algoritmo se compila y se prueba por separado. Todo lo compartido está en cabeceras, sin duplicar código.
- **Pruebas sin librerías externas.** Un mini marco de pruebas en `tests/pruebas.hpp` evita depender de instalar algo para compilar el proyecto.
- **Referencia constante en `vecinos()`.** Los algoritmos recorren la lista de adyacencia sin copiarla, y el compilador impide modificar el grafo desde afuera.
- **Sin lazos ni aristas repetidas.** Mantiene idénticos el modelo de lista y el de matriz. Se admiten pesos negativos en la clase, y es cada algoritmo quien decide si los acepta.
- **Dijkstra rechaza pesos negativos en lugar de devolver un resultado dudoso.** Es la condición de aplicación del algoritmo y deja explícito el contraste con Bellman-Ford.
- **Una arista negativa en un grafo no dirigido cuenta como ciclo negativo**, porque ir y volver por ella reduce la distancia sin límite.

### Verificación

- Las respuestas esperadas de los 23 casos se calcularon a mano y se contrastaron con un oráculo independiente, que busca la distancia mínima enumerando todos los caminos simples. No comparte lógica con ninguno de los tres algoritmos.
- En la red real se calcularon con el oráculo los 15×15 pares: en ninguno hay empate entre rutas óptimas, por lo que cada ruta esperada es única y se puede comparar exacta.
- Se comprobó que el grafo codificado coincide arista por arista con el dibujo de la Fase 1, y que es conexo.
- Resultado de `make test`: cada uno de los tres ejecutables da **74 pruebas correctas, 23 en fallo esperado y 0 fallos.** Los 23 son los casos conocidos de ese algoritmo, que fallan a propósito mientras sea un esqueleto. Si algún caso pasara en ese estado, se cuenta como fallo, para avisar que hay que poner `ALGORITMOS_SON_ESQUELETOS` en `false`.
- Se comprobó que las pruebas detectan errores: alterar un dato de la red (30 por 31 km en Santa Cruz-Warnes) hace fallar las pruebas de datos y los casos afectados; alterar una respuesta esperada (52 por 53) hace fallar la comparación con el oráculo; y poner `ALGORITMOS_SON_ESQUELETOS` en `false` hace que los 23 casos figuren como fallo.
- El código compila con `-Wall -Wextra -Wpedantic` sin advertencias.
- Criterio de salida: se incluyó el grafo y se llamó a los tres algoritmos con la misma firma. `tests/pruebas.hpp` lo verifica: la firma, al compilar, y la llamada con el grafo real, al ejecutar.

### Resultados que conviene citar en el informe

- **Atajo de Portachuelo.** De Santa Cruz a Portachuelo la arista directa mide 73 km, pero la ruta por Warnes y Montero mide 30 + 22 + 19 = 71 km. La arista directa nunca forma parte de una ruta óptima. Sirve para mostrar que el objetivo es la menor distancia y no la menor cantidad de aristas.
- **Par más distante de la red.** San Matías a Guarayos, 967 km, por San Ignacio y Santa Cruz.
- **Forma de la red.** Con 15 nodos y 17 aristas, el grafo es casi un árbol, con solo tres ciclos independientes.

### Pendiente

- Fuente de las distancias de la red.
- Implementar los algoritmos, que se hace en la fase siguiente.

---

## Ajuste de datos: grafo de municipios

**Alimenta:** informe, sección 2 (modelado).

Se agregó un grafo de 55 municipios y 62 aristas, y se reemplazaron las 17 distancias provinciales por las rutas más cortas entre capitales en ese grafo. Los pesos municipales son estimaciones, no distancias oficiales. Este cambio deja sin vigencia las distancias y resultados de la red citados en las fases 1 y 2: ahora la red provincial tiene rutas empatadas, por lo que se cambiaron los casos de prueba para que la ruta esperada siga siendo única. Se agregaron dos pruebas sobre el grafo municipal. Resultado de `make test`: 76 correctas, 23 en fallo esperado y 0 fallos por algoritmo.

---

## Fases 3 a 8 condensadas: algoritmos, validación, complejidad, experimento, teoría e informe

**Alimenta:** informe, secciones 1 y 3 a 10.

Por falta de tiempo del usuario, se hicieron juntas, sin aprobación intermedia, las fases 3 a 8.

### Qué se hizo

- Se implementaron Dijkstra (montículo binario, corte al fijar el destino), Bellman-Ford (con corte anticipado y detección de ciclos negativos que afectan al par) y Floyd-Warshall (con matriz de siguientes para reconstruir la ruta). Se agregó un contador de operaciones para el experimento.
- Se implementó el generador de grafos sintéticos (conexo, reproducible, con generador propio SplitMix64 para que dé el mismo grafo con cualquier compilador).
- Se creó `grafos/programa.cpp`: consola interactiva, consulta directa, validación cruzada y experimento. Es un cuarto `.cpp`, una **desviación** de la regla de tres archivos, aceptada para no duplicar código; `CLAUDE.md` se actualizó.
- `ALGORITMOS_SON_ESQUELETOS` pasó a `false`. Se agregaron pruebas del generador y 120 grafos aleatorios contra el oráculo exhaustivo.
- Se redactaron las secciones 1 y 3 a 10 del informe y se actualizaron README, plan y bitácora.

### Decisiones y por qué

- **Bellman-Ford con corte anticipado:** es la práctica habitual y acelera mucho en la práctica, pero hace que lo medido quede por debajo del peor caso V·E; el informe lo explica.
- **Ciclo negativo solo si afecta al par:** coincide con el contrato de la Fase 2. Bellman-Ford lo decide por alcanzabilidad desde los vértices que aún mejoran en la pasada V; Floyd-Warshall, con los k que tienen d[k][k] < 0.
- **Floyd-Warshall medido hasta V = 800:** por Θ(V³), 1600 tardaría ≈ 8 veces más y 5000 varios minutos.
- **TSP recortado** (era lo primero a recortar según el plan).

### Verificación (resultados reales)

- `make test`: 104 pruebas correctas y 0 fallos en cada algoritmo; validación cruzada con 0 discrepancias en 225 pares de provincias, 3025 de municipios, 66 276 de grafos aleatorios y 16 652 con pesos negativos (12 069 con ciclo negativo).
- Experimento (≈ 6 s): 0 discrepancias de distancia entre los tres algoritmos; Floyd-Warshall hace exactamente V³ operaciones.

### Pendiente

- Fuente de las distancias de la red.
- Revisión del informe por el equipo (en particular la longitud: 5 a 8 páginas) y su exportación a documento.
- Fase 9: presentación y guía de ensayo.

## Versión 2 (esta carpeta)

Esta carpeta es una copia completa de `Grafos_v1/`. Diferencias, y solo estas: (1) los nodos de los grafos de provincias y municipios están en orden alfabético y las aristas se renumeraron (las tablas de nodos y aristas del informe se actualizaron); (2) las cuatro imágenes (los dos grafos y las dos gráficas del experimento) tienen otra paleta y otro dibujo: provincias en círculo, municipios en árbol radial desde Santa Cruz de la Sierra y gráficas con los paneles apilados; (3) la consola muestra cada algoritmo con formato y color propios. El código de los algoritmos no cambió. Tres pruebas dependían de los índices (`indice_de`, el cruce provincias-municipios y la llamada de interfaz) y se adaptaron para usar nombres. Evidencia: `make test` da 104 correctas y 0 fallos en cada algoritmo y la validación cruzada es correcta.

## Correcciones al informe y máquina de Turing

- **Informe.** Se agregó la sección 2.2.1, que describe el grafo de 55 municipios (propiedades, origen de los pesos, tablas de 55 nodos y 62 aristas, cómo salen de él las 17 aristas provinciales y cómo se valida) y se trasladó allí la Figura 2. También se mencionó en la introducción y en las conclusiones.
- **Máquina de Turing.** Se construyó una máquina de una cinta para JFLAP (`docs/maquina_turing/maquina_ruta.jff`) que suma los kilómetros de una ruta en unario y rechaza si un tramo no existe; la sección 8 del informe la describe. Durante la verificación se encontró un error de diseño (borrar el último `1` podía eliminar un tramo de 1 km al final) y se corrigió borrando el primer `1`. Evidencia: `python3 docs/maquina_turing/maquina_turing.py verificar` da `TODO CORRECTO` (307 comprobaciones propias, 225 parejas de provincias, 55 rutas de municipios y 12 consultas al programa).

## Ajustes de la consola y del proyecto de Code::Blocks

- **Enlace en Code::Blocks.** Al probar el proyecto en Windows, la compilación fallaba con decenas de `undefined reference to std::...`. La causa era `Grafos.cbp`: los cuatro `<Unit>` de los `.cpp` tenían `compilerVar="CC"`, de modo que Code::Blocks enlazaba con `gcc` (sin la biblioteca de C++) y no con `g++`. Se cambió a `CPP` en ambas versiones. Se reprodujo el error enlazando un programa mínimo con `gcc` y se comprobó que con `g++` funciona.
- **Selector de red.** La consola interactiva pregunta primero la red (1 Provincias, 2 Municipios), lista sus nodos y después pide origen, destino y algoritmo. En municipios solo se acepta el nombre del municipio, porque un nombre de provincia corresponde a varios municipios. `lista` vuelve a mostrar los nodos. La consulta directa acepta `provincias` o `municipios` como último argumento.
- **Tiempo de ejecución.** Cada resultado muestra el tiempo y las operaciones. Una ejecución dura una fracción de microsegundo y el reloj no la distingue bien, por eso se mide el promedio de 200 ejecuciones. Se agregó la opción 4, que corre los tres algoritmos sobre la misma consulta y muestra una tabla comparativa; también se puede usar como `todos` en la consulta directa.
- **Verificación.** Compilación sin advertencias con `-Wall -Wextra -Wpedantic`; `make test` sigue con 104 pruebas correctas y 0 fallos por algoritmo y 0 discrepancias en la validación cruzada, en ambas versiones. Ejemplo medido (municipios, Santa Cruz de la Sierra a Puerto Quijarro, 761 km): 122 operaciones con Dijkstra, 620 con Bellman-Ford y 166 375 con Floyd-Warshall (55³); en tiempo, Floyd-Warshall tardó cerca de 100 veces más. Los tiempos cambian según el computador.
- **No cambia el informe:** las distancias, los grafos y los resultados del experimento son los mismos.
