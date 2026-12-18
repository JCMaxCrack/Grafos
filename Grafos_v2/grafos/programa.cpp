// Programa principal: consola interactiva, validación cruzada y experimento.
//
//   programa                       consola interactiva (provincias o municipios, con tiempos; versión 2:
//                                  nodos en orden alfabético y salida distinta por algoritmo)
//   programa ruta ORIGEN DESTINO [ALGORITMO|todos] [provincias|municipios]
//   programa validar               los 3 algoritmos coinciden (provincias, municipios, aleatorios)
//   programa experimento CARPETA   mide tiempo y operaciones y escribe CARPETA/resultados.csv
//
// Incluye los tres algoritmos (sin sus main) para compilarlos en un solo ejecutable.

#define GRAFOS_SIN_MAIN
#include "grafos/algoritmos/bellman_ford.cpp"
#include "grafos/algoritmos/dijkstra.cpp"
#include "grafos/algoritmos/floyd_warshall.cpp"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>

#ifdef _WIN32
#include <io.h>
#define GRAFOS_ES_TERMINAL() (_isatty(_fileno(stdout)) != 0)
#else
#include <unistd.h>
#define GRAFOS_ES_TERMINAL() (isatty(fileno(stdout)) != 0)
#endif

#include "grafos/datos_municipios.hpp"
#include "grafos/datos_santa_cruz.hpp"
#include "grafos/generador.hpp"

using namespace grafos;

namespace {

std::string minusculas(std::string s) {
    for (auto& ch : s) ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return s;
}

Algoritmo buscar_algoritmo(const std::string& texto, std::string& nombre) {
    const std::string t = minusculas(texto);
    if (t == "1" || t == "dijkstra" || t == "d") { nombre = "dijkstra"; return dijkstra; }
    if (t == "2" || t == "bellman_ford" || t == "bellman-ford" || t == "bf") { nombre = "bellman_ford"; return bellman_ford; }
    if (t == "3" || t == "floyd_warshall" || t == "floyd-warshall" || t == "fw") { nombre = "floyd_warshall"; return floyd_warshall; }
    return nullptr;
}

// Una red consultable: las 15 capitales de provincia o los 55 municipios.
struct Red {
    std::string nombre;                       // "Provincias" o "Municipios"
    std::string titulo_lista;                 // encabezado al listar los nodos
    const std::vector<datos::Nodo>* nodos;    // nodos de la red (índice, nombre, provincia)
    Grafo grafo;
    bool acepta_provincia;                    // en provincias también se acepta el nombre de la provincia
};

Red red_provincias() {
    return Red{"Provincias", "Capitales (número, capital - provincia)", &datos::NODOS, datos::construir_grafo(), true};
}

Red red_municipios() {
    return Red{"Municipios", "Municipios (número, municipio - provincia)", &datos::MUNICIPIOS, datos::construir_grafo_municipios(), false};
}

// Número de nodo o nombre (sin distinguir mayúsculas) dentro de la red. -1 si no existe.
// En la red de provincias también se acepta el nombre de la provincia; en la de municipios no,
// porque una provincia tiene varios municipios.
int resolver_nodo(const std::string& texto, const Red& red) {
    const auto& nodos = *red.nodos;
    if (!texto.empty() && std::all_of(texto.begin(), texto.end(), [](unsigned char c) { return std::isdigit(c); })) {
        const long v = std::stol(texto.substr(0, 9));
        return v < static_cast<long>(nodos.size()) ? static_cast<int>(v) : -1;
    }
    const std::string t = minusculas(texto);
    for (const auto& nodo : nodos) {
        if (minusculas(nodo.capital) == t) return nodo.indice;
        if (red.acepta_provincia && minusculas(nodo.provincia) == t) return nodo.indice;
    }
    return -1;
}

// ----------------------------------------------------------------------
// Medición del tiempo de ejecución
// ----------------------------------------------------------------------
// Una sola ejecución sobre una red pequeña dura microsegundos y el reloj no la distingue bien,
// así que cada algoritmo se ejecuta REPETICIONES_TIEMPO veces y se informa el promedio.
constexpr int REPETICIONES_TIEMPO = 200;

struct Medicion {
    double microsegundos = 0;
    unsigned long long operaciones = 0;
    double distancia = std::numeric_limits<double>::infinity();
    bool hay_ruta = false;
};

Medicion medir(Algoritmo alg, const Grafo& g, int o, int d) {
    Medicion m;
    OPERACIONES = 0;
    volatile double sumidero = alg(g, o, d).first;  // primera ejecución: cuenta operaciones y calienta
    m.operaciones = OPERACIONES;
    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < REPETICIONES_TIEMPO; ++i) sumidero = alg(g, o, d).first;
    const auto t1 = std::chrono::steady_clock::now();
    (void)sumidero;
    m.microsegundos = std::chrono::duration<double, std::micro>(t1 - t0).count() / REPETICIONES_TIEMPO;
    return m;
}

std::string microseg(double valor) {
    std::ostringstream s;
    s << std::fixed << std::setprecision(3) << valor << " µs";
    return s.str();
}

// ----------------------------------------------------------------------
// Presentación visual (versión 2): cada algoritmo se ve distinto.
//
//   Dijkstra       cian      ruta en cadena horizontal, marco doble
//   Bellman-Ford   amarillo  ruta en lista vertical con km acumulados, marco simple
//   Floyd-Warshall magenta   ruta en tabla de tramos, marco de puntos
//
// Los colores ANSI se activan solo si la salida es una terminal. NO_COLOR los
// apaga siempre y GRAFOS_COLOR=1 los fuerza (por ejemplo, al redirigir a less -R).
// ----------------------------------------------------------------------
bool usar_color() {
    static const bool activo = [] {
        if (std::getenv("NO_COLOR") != nullptr) return false;
        if (!grafos::consola_acepta_ansi()) return false;  // consola de Windows sin colores ANSI
        const char* forzar = std::getenv("GRAFOS_COLOR");
        if (forzar != nullptr && std::string(forzar) == "1") return true;
        return GRAFOS_ES_TERMINAL();
    }();
    return activo;
}

struct Estilo {
    const char* color;      // código ANSI
    const char* simbolo;    // marca del algoritmo
    const char* titulo;     // nombre para el encabezado
    const char* flecha;     // separador de la cadena
    const char* esq[4];     // esquinas: sup-izq, sup-der, inf-izq, inf-der
    const char* horiz;
    const char* vert;
};

const Estilo& estilo_de(const std::string& nombre) {
    static const Estilo DIJKSTRA = {"\033[1;36m", "◆", "DIJKSTRA", " ──▶ ", {"╔", "╗", "╚", "╝"}, "═", "║"};
    static const Estilo BELLMAN = {"\033[1;33m", "▣", "BELLMAN-FORD", " ══▷ ", {"┌", "┐", "└", "┘"}, "─", "│"};
    static const Estilo FLOYD = {"\033[1;35m", "●", "FLOYD-WARSHALL", " ··> ", {"+", "+", "+", "+"}, "·", ":"};
    if (nombre == "bellman_ford") return BELLMAN;
    if (nombre == "floyd_warshall") return FLOYD;
    return DIJKSTRA;
}

std::string pintar(const std::string& texto, const char* codigo) {
    return usar_color() ? std::string(codigo) + texto + "\033[0m" : texto;
}

// Ancho en pantalla de un texto UTF-8 (cuenta caracteres, no bytes).
std::size_t ancho(const std::string& s) {
    std::size_t n = 0;
    for (const unsigned char c : s) {
        if ((c & 0xC0) != 0x80) ++n;
    }
    return n;
}

std::string repetir(const std::string& s, std::size_t veces) {
    std::string r;
    for (std::size_t i = 0; i < veces; ++i) r += s;
    return r;
}

std::string con_relleno(const std::string& s, std::size_t a) {
    return s + std::string(a > ancho(s) ? a - ancho(s) : 0, ' ');
}

double peso_tramo(const Grafo& g, int u, int v) {
    double mejor = std::numeric_limits<double>::infinity();
    for (const auto& [w, peso] : g.vecinos(u)) {
        if (w == v) mejor = std::min(mejor, static_cast<double>(peso));
    }
    return mejor;
}

std::string km(double valor) {
    std::ostringstream s;
    s << valor << " km";
    return s.str();
}

// Marco con el título del algoritmo, con los trazos de su estilo.
void imprimir_marco(const Estilo& e, const std::string& titulo) {
    const std::size_t a = ancho(titulo);
    const auto borde = [&](const char* izq, const char* der) {
        return pintar(std::string(izq) + repetir(e.horiz, a + 2) + der, e.color);
    };
    std::cout << borde(e.esq[0], e.esq[1]) << "\n";
    std::cout << pintar(e.vert, e.color) << " " << pintar(con_relleno(titulo, a), e.color) << " " << pintar(e.vert, e.color) << "\n";
    std::cout << borde(e.esq[2], e.esq[3]) << "\n";
}

int mostrar_ruta(const Grafo& g, Algoritmo alg, const std::string& nombre, int o, int d, Medicion* resultado = nullptr) {
    const Estilo& e = estilo_de(nombre);
    try {
        Medicion m = medir(alg, g, o, d);
        const auto [dist, ruta] = alg(g, o, d);
        m.distancia = dist;
        m.hay_ruta = !ruta.empty();
        if (resultado != nullptr) *resultado = m;
        const unsigned long long operaciones = m.operaciones;
        const std::string encabezado = std::string(e.simbolo) + " " + e.titulo + "  " + g.nombre(o) + " → " + g.nombre(d);
        std::cout << "\n";
        imprimir_marco(e, encabezado);
        if (ruta.empty()) {
            std::cout << pintar("✗ ", "\033[1;31m") << "No hay conexión entre " << g.nombre(o) << " y " << g.nombre(d) << ".\n";
            std::cout << pintar("  Tiempo de ejecución: ", e.color) << microseg(m.microsegundos)
                      << pintar(" (promedio de " + std::to_string(REPETICIONES_TIEMPO) + " ejecuciones)", "\033[0;90m") << "\n";
            return 0;
        }
        if (nombre == "dijkstra") {
            // Cadena horizontal: A ──▶ B ──▶ C
            std::cout << "  ";
            for (std::size_t i = 0; i < ruta.size(); ++i) {
                if (i) std::cout << pintar(e.flecha, e.color);
                std::cout << pintar("[" + g.nombre(ruta[i]) + "]", i == 0 || i + 1 == ruta.size() ? "\033[1;32m" : "\033[0;36m");
            }
            std::cout << "\n";
        } else if (nombre == "bellman_ford") {
            // Lista vertical con kilómetros acumulados.
            double acumulado = 0;
            for (std::size_t i = 0; i < ruta.size(); ++i) {
                if (i) acumulado += peso_tramo(g, ruta[i - 1], ruta[i]);
                std::cout << "  " << pintar(i == 0 ? "▶" : (i + 1 == ruta.size() ? "■" : "│"), e.color) << " "
                          << con_relleno(g.nombre(ruta[i]), 28) << pintar(km(acumulado), "\033[0;33m") << "\n";
            }
        } else {
            // Tabla de tramos: desde | hasta | km.
            std::cout << "  " << pintar(con_relleno("Desde", 26) + con_relleno("Hasta", 26) + "Tramo", e.color) << "\n";
            std::cout << "  " << pintar(repetir("·", 60), e.color) << "\n";
            for (std::size_t i = 0; i + 1 < ruta.size(); ++i) {
                std::cout << "  " << con_relleno(g.nombre(ruta[i]), 26) << con_relleno(g.nombre(ruta[i + 1]), 26)
                          << km(peso_tramo(g, ruta[i], ruta[i + 1])) << "\n";
            }
            if (ruta.size() == 1) std::cout << "  (origen y destino coinciden)\n";
            std::cout << "  " << pintar(repetir("·", 60), e.color) << "\n";
        }
        std::cout << pintar("  Distancia total: ", e.color) << km(dist) << "   "
                  << pintar("Paradas: ", e.color) << ruta.size() << "   "
                  << pintar("Operaciones: ", e.color) << operaciones << "\n";
        std::cout << pintar("  Tiempo de ejecución: ", e.color) << microseg(m.microsegundos)
                  << pintar(" (promedio de " + std::to_string(REPETICIONES_TIEMPO) + " ejecuciones)", "\033[0;90m") << "\n";
        return 0;
    } catch (const std::exception& ex) {
        std::cout << pintar("✗ Error: ", "\033[1;31m") << ex.what() << "\n";
        return 1;
    }
}

std::string resaltar(const std::string& texto) { return pintar(texto, "\033[1;32m"); }

std::string titulo_de(const std::string& nombre) {
    if (nombre == "bellman_ford") return "Bellman-Ford";
    if (nombre == "floyd_warshall") return "Floyd-Warshall";
    return "Dijkstra";
}

void listar_nodos(const Red& red) {
    std::cout << "\n" << pintar(red.titulo_lista + ", en orden alfabético:", "\033[1;32m") << "\n";
    for (const auto& n : *red.nodos) {
        std::cout << "  " << pintar(std::to_string(n.indice).insert(0, n.indice < 10 ? " " : ""), "\033[1;32m") << "  " << n.capital << " - "
                  << pintar(n.provincia, "\033[0;90m") << "\n";
    }
}

// Corre los tres algoritmos sobre la misma consulta: muestra el resultado de cada uno (con su
// tiempo de ejecución) y una tabla para compararlos.
int comparar_tres(const Grafo& g, int o, int d) {
    struct Fila { std::string nombre; Medicion m; };
    std::vector<Fila> filas;
    int estado = 0;
    for (const auto& nombre : NOMBRES_ALGORITMOS) {
        std::string nom;
        const Algoritmo alg = buscar_algoritmo(nombre, nom);
        Medicion m;
        const int e = mostrar_ruta(g, alg, nom, o, d, &m);
        estado |= e;
        if (e == 0) filas.push_back({nom, m});
    }
    if (filas.empty()) return estado;
    std::cout << "\n" << resaltar("Comparación: " + g.nombre(o) + " -> " + g.nombre(d)) << "\n";
    std::cout << "  " << std::left << std::setw(16) << "Algoritmo" << std::right << std::setw(12) << "Distancia" << std::setw(14) << "Operaciones"
              << std::setw(17) << "Tiempo (µs)" << "\n";
    const Fila* mas_rapida = &filas[0];
    bool coinciden = true;
    for (const auto& f : filas) {
        std::ostringstream dist;
        if (f.m.hay_ruta) dist << f.m.distancia << " km"; else dist << "sin ruta";
        std::ostringstream tiempo;
        tiempo << std::fixed << std::setprecision(3) << f.m.microsegundos;
        std::cout << "  " << std::left << std::setw(16) << titulo_de(f.nombre) << std::right << std::setw(12) << dist.str()
                  << std::setw(14) << f.m.operaciones << std::setw(16) << tiempo.str() << "\n";
        if (f.m.microsegundos < mas_rapida->m.microsegundos) mas_rapida = &f;
        if (f.m.hay_ruta != filas[0].m.hay_ruta || std::abs(f.m.distancia - filas[0].m.distancia) > 1e-9) coinciden = false;
    }
    std::cout << "  Los tres " << (coinciden ? "coinciden" : "NO coinciden") << " en la distancia. Más rápido en esta consulta: "
              << titulo_de(mas_rapida->nombre) << ".\n";
    return estado;
}

int interactivo() {
    const Red provincias = red_provincias();
    const Red municipios = red_municipios();
    std::cout << "Rutas óptimas en Santa Cruz: provincias (15 capitales) y municipios (55), redes simplificadas\n";
    std::cout << "Escriba 'salir' en cualquier pregunta para terminar y 'lista' para ver de nuevo los nodos.\n";
    std::string linea;
    const auto preguntar = [&](const std::string& texto) {
        std::cout << texto << std::flush;
        if (!std::getline(std::cin, linea)) return false;
        while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.back()))) linea.pop_back();
        while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.front()))) linea.erase(linea.begin());
        return minusculas(linea) != "salir";
    };
    const Red* red = nullptr;  // red elegida; se conserva entre consultas
    // Pide un nodo de la red actual. Devuelve 0 si el usuario quiere salir, 1 si es válido y 2 si no lo es.
    const auto pedir_nodo = [&](const std::string& pregunta, int& nodo) {
        while (true) {
            if (!preguntar(pregunta)) return 0;
            if (minusculas(linea) == "lista") { listar_nodos(*red); continue; }
            nodo = resolver_nodo(linea, *red);
            return nodo < 0 ? 2 : 1;
        }
    };
    while (true) {
        std::cout << "\n";
        const std::string actual = red == &municipios ? "2" : "1";
        if (!preguntar("Red (1 Provincias, 2 Municipios) [" + actual + "]: ")) return 0;
        const std::string t = minusculas(linea.empty() ? actual : linea);
        const Red* elegida = nullptr;
        if (t == "1" || t == "provincias" || t == "p") elegida = &provincias;
        else if (t == "2" || t == "municipios" || t == "m") elegida = &municipios;
        if (elegida == nullptr) { std::cout << "Red no válida. Escriba 1 (Provincias) o 2 (Municipios).\n"; continue; }
        const bool cambio = elegida != red;
        red = elegida;
        if (cambio) listar_nodos(*red);
        const std::string ayuda = "Use un número de 0 a " + std::to_string(red->nodos->size() - 1) + " o el nombre " +
                                  (red->acepta_provincia ? "de la capital o de la provincia" : "del municipio") + " ('lista' muestra los nodos).";
        int o = -1, d = -1;
        int r = pedir_nodo("Origen (número o nombre): ", o);
        if (r == 0) return 0;
        if (r == 2) { std::cout << "Origen no válido. " << ayuda << "\n"; continue; }
        r = pedir_nodo("Destino (número o nombre): ", d);
        if (r == 0) return 0;
        if (r == 2) { std::cout << "Destino no válido. " << ayuda << "\n"; continue; }
        std::string nombre;
        Algoritmo alg = nullptr;
        bool todos = false;
        while (alg == nullptr && !todos) {
            if (!preguntar("Algoritmo (1 Dijkstra, 2 Bellman-Ford, 3 Floyd-Warshall, 4 Los tres y comparar) [1]: ")) return 0;
            const std::string a = minusculas(linea.empty() ? "1" : linea);
            if (a == "4" || a == "todos" || a == "t") { todos = true; break; }
            alg = buscar_algoritmo(a, nombre);
            if (alg == nullptr) std::cout << "Algoritmo no válido.\n";
        }
        std::cout << "\n";
        if (todos) comparar_tres(red->grafo, o, d);
        else mostrar_ruta(red->grafo, alg, nombre, o, d);
    }
}

// ----------------------------------------------------------------------
// Validación cruzada
// ----------------------------------------------------------------------
struct Salida { bool error; double dist; std::vector<int> ruta; };

Salida llamar(Algoritmo a, const Grafo& g, int o, int d) {
    try {
        auto r = a(g, o, d);
        return {false, r.first, r.second};
    } catch (const CicloNegativoError&) {
        return {true, 0, {}};
    }
}

bool ruta_valida(const Grafo& g, const Salida& s, int o, int d) {
    if (s.ruta.empty()) return s.dist == std::numeric_limits<double>::infinity();
    if (s.ruta.front() != o || s.ruta.back() != d) return false;
    double total = 0;
    for (std::size_t i = 0; i + 1 < s.ruta.size(); ++i) {
        bool hallada = false;
        for (const auto& [v, w] : g.vecinos(s.ruta[i])) {
            if (v == s.ruta[i + 1]) { total += w; hallada = true; break; }
        }
        if (!hallada) return false;
    }
    return std::abs(total - s.dist) < 1e-9;
}

// Compara los tres algoritmos en todos los pares de g. Devuelve la cantidad de discrepancias.
long comparar(const std::string& etiqueta, const Grafo& g, bool con_dijkstra) {
    long pares = 0, malos = 0;
    for (int o = 0; o < g.n_vertices(); ++o) {
        for (int d = 0; d < g.n_vertices(); ++d) {
            ++pares;
            const Salida bf = llamar(bellman_ford, g, o, d);
            const Salida fw = llamar(floyd_warshall, g, o, d);
            bool ok = bf.error == fw.error && (bf.error || (std::abs(bf.dist - fw.dist) < 1e-9 && ruta_valida(g, bf, o, d) && ruta_valida(g, fw, o, d)));
            if (con_dijkstra) {
                const Salida dj = llamar(dijkstra, g, o, d);
                ok = ok && !dj.error && std::abs(dj.dist - bf.dist) < 1e-9 && ruta_valida(g, dj, o, d);
            }
            if (!ok) ++malos;
        }
    }
    std::cout << etiqueta << ": " << pares << " pares, " << malos << " discrepancias\n";
    return malos;
}

int validar() {
    long malos = 0;
    malos += comparar("Provincias (15x15)", datos::construir_grafo(), true);
    malos += comparar("Municipios (55x55)", datos::construir_grafo_municipios(), true);
    long total = 0;
    for (int semilla = 1; semilla <= 200; ++semilla) {
        const int n = 3 + semilla % 28;
        const double dens = 0.05 + 0.1 * (semilla % 10);
        const Grafo g = generar_grafo(n, std::min(dens, 1.0), static_cast<std::uint64_t>(semilla), 1, 50, semilla % 4 == 0);
        std::ostringstream sin_salida;
        auto* viejo = std::cout.rdbuf(sin_salida.rdbuf());
        const long m = comparar("", g, true);
        std::cout.rdbuf(viejo);
        total += static_cast<long>(n) * n;
        malos += m;
    }
    std::cout << "Aleatorios (200 grafos, sin pesos negativos, dirigidos y no dirigidos): " << total << " pares\n";
    // Con pesos negativos solo se comparan Bellman-Ford y Floyd-Warshall (Dijkstra los rechaza).
    long neg_pares = 0, neg_malos = 0, neg_con_ciclo = 0;
    for (int semilla = 1; semilla <= 200; ++semilla) {
        const int n = 3 + semilla % 12;
        const Grafo g = generar_grafo(n, 0.3, static_cast<std::uint64_t>(1000 + semilla), -3, 12, true);
        for (int o = 0; o < n; ++o) {
            for (int d = 0; d < n; ++d) {
                ++neg_pares;
                const Salida bf = llamar(bellman_ford, g, o, d);
                const Salida fw = llamar(floyd_warshall, g, o, d);
                neg_con_ciclo += bf.error ? 1 : 0;
                if (bf.error != fw.error || (!bf.error && (std::abs(bf.dist - fw.dist) > 1e-9 || !ruta_valida(g, bf, o, d) || !ruta_valida(g, fw, o, d)))) ++neg_malos;
            }
        }
    }
    std::cout << "Pesos negativos, grafos dirigidos (Bellman-Ford vs Floyd-Warshall): " << neg_pares << " pares ("
              << neg_con_ciclo << " con ciclo negativo detectado), " << neg_malos << " discrepancias\n";
    malos += neg_malos;
    std::cout << (malos == 0 ? "VALIDACION CORRECTA: los algoritmos coinciden en todos los casos\n" : "VALIDACION FALLIDA\n");
    return malos == 0 ? 0 : 1;
}

// ----------------------------------------------------------------------
// Experimento
// ----------------------------------------------------------------------
int experimento(const std::string& carpeta) {
    const std::vector<int> tamanos = {50, 100, 200, 400, 800, 1600};
    constexpr int REPETICIONES = 5;
    constexpr int LIMITE_FW = 800;  // Floyd-Warshall: Θ(V³), se omite por encima de este tamaño
    const std::vector<std::pair<std::string, double>> tipos = {{"dispersa", -1.0}, {"densa", 0.25}};  // dispersa: grado medio 6
    std::ofstream csv(carpeta + "/resultados.csv");
    if (!csv) { std::cerr << "No se pudo escribir en " << carpeta << "\n"; return 1; }
    csv << "tipo,n,aristas,repeticion,algoritmo,tiempo_ms,operaciones,distancia\n";
    std::map<std::string, std::vector<std::pair<double, unsigned long long>>> acum;  // clave tipo|n|alg
    long discrepancias = 0;
    for (const auto& [tipo, dens_fija] : tipos) {
        for (const int n : tamanos) {
            if (tipo == "densa" && n > 800) continue;
            const double dens = dens_fija < 0 ? std::min(1.0, 6.0 / (n - 1)) : dens_fija;
            for (int rep = 0; rep < REPETICIONES; ++rep) {
                const Grafo g = generar_grafo(n, dens, static_cast<std::uint64_t>(n) * 100 + static_cast<std::uint64_t>(rep), 1, 100);
                detalle_generador::Rng rng{static_cast<std::uint64_t>(rep) + 7};
                const int o = static_cast<int>(rng.hasta(static_cast<std::uint64_t>(n)));
                int d = static_cast<int>(rng.hasta(static_cast<std::uint64_t>(n)));
                if (d == o) d = (o + 1) % n;
                double referencia = -1;
                for (const auto& nombre : NOMBRES_ALGORITMOS) {
                    if (nombre == "floyd_warshall" && n > LIMITE_FW) continue;
                    std::string nom;
                    const Algoritmo alg = buscar_algoritmo(nombre, nom);
                    OPERACIONES = 0;
                    const auto t0 = std::chrono::steady_clock::now();
                    const auto r = alg(g, o, d);
                    const auto t1 = std::chrono::steady_clock::now();
                    const double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
                    if (referencia < 0) referencia = r.first;
                    if (std::abs(referencia - r.first) > 1e-9) ++discrepancias;
                    csv << tipo << "," << n << "," << g.n_aristas() << "," << rep << "," << nombre << "," << ms << "," << OPERACIONES << "," << r.first << "\n";
                    acum[tipo + "|" + std::to_string(n) + "|" + nombre].emplace_back(ms, OPERACIONES);
                }
            }
        }
    }
    const auto mediana = [](std::vector<double> v) { std::sort(v.begin(), v.end()); return v[v.size() / 2]; };
    std::cout << "| Tipo | V | Algoritmo | Tiempo mediano (ms) | Operaciones medianas |\n|---|---|---|---|---|\n";
    for (const auto& [tipo, dens] : tipos) {
        (void)dens;
        for (const int n : tamanos) {
            for (const auto& nombre : NOMBRES_ALGORITMOS) {
                const auto it = acum.find(tipo + "|" + std::to_string(n) + "|" + nombre);
                if (it == acum.end()) continue;
                std::vector<double> t, op;
                for (const auto& [ms, ops] : it->second) { t.push_back(ms); op.push_back(static_cast<double>(ops)); }
                std::cout << "| " << tipo << " | " << n << " | " << nombre << " | " << std::fixed << std::setprecision(3) << mediana(t)
                          << " | " << std::setprecision(0) << mediana(op) << " |\n";
            }
        }
    }
    std::cerr << "Discrepancias de distancia entre algoritmos: " << discrepancias << "\n";
    return discrepancias == 0 ? 0 : 1;
}

}  // namespace

int main(int argc, char** argv) {
    const std::vector<std::string> args(argv + 1, argv + argc);
    if (args.empty()) return interactivo();
    if (args[0] == "validar") return validar();
    if (args[0] == "experimento" && args.size() == 2) return experimento(args[1]);
    if (args[0] == "ruta" && args.size() >= 3 && args.size() <= 5) {
        // programa ruta ORIGEN DESTINO [ALGORITMO] [provincias|municipios]
        std::string alg_texto = "dijkstra";
        bool usar_municipios = false;
        for (std::size_t i = 3; i < args.size(); ++i) {
            const std::string t = minusculas(args[i]);
            if (t == "provincias") usar_municipios = false;
            else if (t == "municipios") usar_municipios = true;
            else alg_texto = args[i];
        }
        const Red red = usar_municipios ? red_municipios() : red_provincias();
        const int o = resolver_nodo(args[1], red);
        const int d = resolver_nodo(args[2], red);
        if (o < 0 || d < 0) { std::cerr << "Argumentos no válidos.\n"; return 2; }
        const std::string t = minusculas(alg_texto);
        if (t == "4" || t == "todos") return comparar_tres(red.grafo, o, d);
        std::string nombre;
        Algoritmo alg = buscar_algoritmo(alg_texto, nombre);
        if (alg == nullptr) { std::cerr << "Argumentos no válidos.\n"; return 2; }
        return mostrar_ruta(red.grafo, alg, nombre, o, d);
    }
    std::cerr << "Uso: programa [ruta ORIGEN DESTINO [ALGORITMO|todos] [provincias|municipios] | validar | experimento CARPETA]\n";
    return 2;
}
