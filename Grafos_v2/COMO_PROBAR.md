# Cómo probar todo con Code::Blocks (versión 2)

Esta guía parte de cero. Para la parte de C++ solo necesitas **Code::Blocks con MinGW** (el compilador). Para la máquina de Turing hace falta además Java y JFLAP (paso 8).

## 1. Qué instalar

| Para qué | Qué instalar | Obligatorio |
| --- | --- | --- |
| Compilar y correr el programa, las pruebas, la validación y el experimento | **Code::Blocks con MinGW**: en codeblocks.org → *Downloads* → *Binary release* → Windows, el archivo cuyo nombre termina en **`-mingw-setup.exe`** | Sí |
| Abrir la máquina de Turing | **Java** (por ejemplo, Eclipse Temurin en adoptium.net) y **JFLAP** (`JFLAP.jar` desde jflap.org) | Solo para el paso 8 |
| Leer el informe (`.md`) | Cualquier editor de texto, o verlo directamente en GitHub | No |
| Regenerar imágenes o correr el verificador `.py` | Python y matplotlib | No (las imágenes ya vienen hechas) |

Importante: el instalador de Code::Blocks **sin** "mingw" en el nombre no trae compilador y nada compilará. Para comprobarlo, en Code::Blocks abra *Settings → Compiler*: debe aparecer *GNU GCC Compiler* y, en *Toolchain executables*, una carpeta `MinGW` con `g++.exe`.

## 2. Descargar el proyecto

1. Entre a https://github.com/JCMaxCrack/Grafos.
2. Botón verde **Code → Download ZIP**.
3. Extraiga el ZIP. Dentro hay dos carpetas independientes: `Grafos_v1` y `Grafos_v2`.
4. Si algo falla por la ruta de la carpeta, muévala a una ruta corta sin tildes, por ejemplo `C:\Grafos`.

## 3. Abrir el proyecto

Haga doble clic en **`Grafos.cbp`**, que está dentro de la carpeta de esta versión. En el panel *Projects* verá un solo proyecto, "Grafos". Los archivos están agrupados por objetivo.

El proyecto tiene 6 **objetivos** (*build targets*). El objetivo activo se elige en el menú desplegable de la barra de herramientas, junto a los botones de compilar:

| Objetivo | Qué hace |
| --- | --- |
| `pruebas_dijkstra` | Pruebas de Dijkstra |
| `pruebas_bellman_ford` | Pruebas de Bellman-Ford |
| `pruebas_floyd_warshall` | Pruebas de Floyd-Warshall |
| `validar` | Validación cruzada de los tres algoritmos |
| `programa` | Consola interactiva |
| `experimento` | Experimento de tiempos y operaciones |

## 4. Correr las pruebas de los tres algoritmos

Para cada objetivo `pruebas_*`:

1. Elíjalo en el menú desplegable.
2. Pulse **F9** (*Build → Build and run*).
3. Se abre una ventana negra. Debe terminar con una línea como:

```
dijkstra: 104 correctas, 0 en fallo esperado (xfailed), 0 fallos
```

(`bellman_ford: ...` y `floyd_warshall: ...` con los mismos números). Cualquier cifra distinta de 0 en "fallos" es un problema.

## 5. Validación cruzada

Objetivo `validar` → **F9**. Debe terminar con:

```
VALIDACION CORRECTA: los algoritmos coinciden en todos los casos
```

Antes aparecen las líneas de provincias (15x15, 225 pares), municipios (55x55, 3025 pares) y los grafos aleatorios, todas con 0 discrepancias.

## 6. Consola interactiva

Objetivo `programa` → **F9**. El programa hace estas preguntas, en este orden:

1. **Red:** `1` Provincias (15 capitales) o `2` Municipios (55). Con Enter se mantiene la red de la consulta anterior. Al elegir una red, el programa lista sus nodos con su número.
2. **Origen** y **destino:** el número o el nombre (sin importar mayúsculas). En provincias también vale el nombre de la provincia; en municipios, solo el del municipio. Escriba `lista` para ver de nuevo los nodos.
3. **Algoritmo:** `1` Dijkstra, `2` Bellman-Ford, `3` Floyd-Warshall o `4` los tres a la vez. Con Enter se usa Dijkstra.

Cada resultado muestra la ruta, la distancia total, el **tiempo de ejecución** y el número de operaciones. Una sola ejecución dura una fracción de microsegundo, así que cada algoritmo se ejecuta 200 veces y se informa el **promedio** en µs. Con la opción `4` se ven los tres resultados y una tabla que los compara (distancia, operaciones y tiempo, con el más rápido de esa consulta). Los tiempos cambian de un computador a otro y entre ejecuciones; las operaciones no. Para terminar, escriba `salir`.

Ejemplo: red `1` (Provincias), origen `12` (Santa Cruz de la Sierra), destino `5` (Montero), algoritmo `1`. Resultado esperado: **52 km**, pasando por Warnes. Ejemplo con municipios: red `2`, origen `Cotoca`, destino `Camiri`, algoritmo `4`.

En esta versión los nodos van en orden alfabético (por eso, en provincias, Santa Cruz es el 12 y Montero el 5) y cada algoritmo se muestra con su propio formato y color: Dijkstra en cian con la ruta en cadena, Bellman-Ford en amarillo con los kilómetros acumulados y Floyd-Warshall en magenta con una tabla de tramos.

Para una consulta directa, vaya a *Project → Set programs' arguments…*, elija el objetivo `programa` y escriba en *Program arguments*, por ejemplo: `ruta "Santa Cruz de la Sierra" Montero fw` (el algoritmo puede ser `dijkstra`, `bf`, `fw` o `todos`). Para municipios, agregue `municipios` al final: `ruta Cotoca Camiri todos municipios`. Use el nombre completo; "Santa Cruz" solo no se reconoce.

## 7. Experimento (opcional)

Objetivo `experimento` → **F9**. Tarda unos 6 segundos y reescribe `docs\experimentos\resultados.csv` con tiempos nuevos (los tiempos cambian según el computador; las operaciones no). Para volver a dibujar las gráficas hace falta Python con matplotlib: `python docs\experimentos\graficar.py docs\experimentos`.

## 8. Máquina de Turing en JFLAP

1. Instale Java (adoptium.net) y descargue `JFLAP.jar` de jflap.org. Abra JFLAP con doble clic en el `.jar`, o con `java -jar JFLAP.jar` en una consola.
2. En el menú principal de JFLAP elija *File → Open* y seleccione `docs\maquina_turing\maquina_ruta.jff`.
3. Para una cinta suelta: *Input → Step…*, escriba `11#111` y avance con *Step*. La máquina termina en el estado `q3` con cinco `1` en la cinta (2 + 3).
4. Para correr varias a la vez: *Input → Multiple Run*, botón *Load Inputs*, elija `docs\maquina_turing\entradas_jflap.txt` y pulse *Run Inputs*. Las cuatro primeras cintas (las rutas del README de esa carpeta) deben **aceptar** y la última (`30#x`, un tramo inexistente) debe **rechazar**.

El detalle de estados, transiciones y ejemplos está en `docs\maquina_turing\README.md`.

## 9. Si algo falla

- *"g++ not found" o "can't find compiler executable"*: Code::Blocks se instaló sin MinGW. Reinstale con el archivo `-mingw-setup.exe`.
- *Aparecen letras raras donde van las tildes*: el programa cambia la consola a UTF-8 al iniciar, así que no debería pasar. Si ocurre, ejecute `chcp 65001` en una consola de Windows antes de correr el `.exe` de la carpeta `build`.
- *No compila y el error menciona `grafos/...`*: abrió un archivo suelto en vez de `Grafos.cbp`. Cierre todo y abra `Grafos.cbp`.
- *Muchos errores `undefined reference to std::...` al compilar*: el `Grafos.cbp` antiguo marcaba los `.cpp` como código C (`compilerVar="CC"`) y Code::Blocks los enlazaba sin la biblioteca de C++. Ya está corregido (`CPP`): ejecute `git pull`, luego *Build → Clean* y vuelva a compilar.
- *Cualquier otro error*: copie el texto de la pestaña *Build log* (abajo en Code::Blocks) y envíelo.
