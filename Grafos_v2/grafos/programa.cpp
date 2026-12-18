// Programa principal: consola interactiva, validación cruzada y experimento.
//
//   programa                       consola interactiva (red de 15 provincias, versión 2:
//                                  nodos en orden alfabético y salida distinta por algoritmo)
//   programa ruta ORIGEN DESTINO [ALGORITMO]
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

// Número de nodo, nombre de capital o de provincia (sin distinguir mayúsculas). -1 si no existe.
int resolver_nodo(const std::string& texto) {
    if (!texto.empty() && std::all_of(texto.begin(), texto.end(), [](unsigned char c) { return std::isdigit(c); })) {
        const long v = std::stol(texto.substr(0, 9));
        return v < static_cast<long>(datos::NODOS.size()) ? static_cast<int>(v) : -1;
    }
    const std::string t = minusculas(texto);
    for (const auto& nodo : datos::NODOS) {
        if (minusculas(nodo.capital) == t || minusculas(nodo.provincia) == t) return nodo.indice;
    }
    return -1;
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

int mostrar_ruta(const Grafo& g, Algoritmo alg, const std::string& nombre, int o, int d) {
    const Estilo& e = estilo_de(nombre);
    try {
        OPERACIONES = 0;
        const auto [dist, ruta] = alg(g, o, d);
        const unsigned long long operaciones = OPERACIONES;
        const std::string encabezado = std::string(e.simbolo) + " " + e.titulo + "  " + g.nombre(o) + " → " + g.nombre(d);
        std::cout << "\n";
        imprimir_marco(e, encabezado);
        if (ruta.empty()) {
            std::cout << pintar("✗ ", "\033[1;31m") << "No hay conexión entre " << g.nombre(o) << " y " << g.nombre(d) << ".\n";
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
        return 0;
    } catch (const std::exception& ex) {
        std::cout << pintar("✗ Error: ", "\033[1;31m") << ex.what() << "\n";
        return 1;
    }
}

void listar_nodos() {
    std::cout << "\n" << pintar("Capitales (número, capital - provincia), en orden alfabético:", "\033[1;32m") << "\n";
    for (const auto& n : datos::NODOS) {
        std::cout << "  " << pintar(std::to_string(n.indice).insert(0, n.indice < 10 ? " " : ""), "\033[1;32m") << "  " << n.capital << " - "
                  << pintar(n.provincia, "\033[0;90m") << "\n";
    }
}

int interactivo() {
    const Grafo g = datos::construir_grafo();
    std::cout << "Rutas óptimas entre provincias de Santa Cruz (red simplificada, " << g.descripcion() << ")\n";
    listar_nodos();
    std::cout << "Escriba 'salir' en cualquier pregunta para terminar.\n";
    std::string linea;
    const auto preguntar = [&](const std::string& texto) {
        std::cout << texto << std::flush;
        if (!std::getline(std::cin, linea)) return false;
        while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.back()))) linea.pop_back();
        while (!linea.empty() && std::isspace(static_cast<unsigned char>(linea.front()))) linea.erase(linea.begin());
        return minusculas(linea) != "salir";
    };
    while (true) {
        std::cout << "\n";
        if (!preguntar("Origen (número o nombre): ")) return 0;
        const int o = resolver_nodo(linea);
        if (o < 0) { std::cout << "Origen no válido. Use un número de 0 a 14 o el nombre de la capital o provincia.\n"; continue; }
        if (!preguntar("Destino (número o nombre): ")) return 0;
        const int d = resolver_nodo(linea);
        if (d < 0) { std::cout << "Destino no válido.\n"; continue; }
        std::string nombre;
        Algoritmo alg = nullptr;
        while (alg == nullptr) {
            if (!preguntar("Algoritmo (1 Dijkstra, 2 Bellman-Ford, 3 Floyd-Warshall) [1]: ")) return 0;
            alg = buscar_algoritmo(linea.empty() ? "1" : linea, nombre);
            if (alg == nullptr) std::cout << "Algoritmo no válido.\n";
        }
        mostrar_ruta(g, alg, nombre, o, d);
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
    if (args[0] == "ruta" && (args.size() == 3 || args.size() == 4)) {
        const int o = resolver_nodo(args[1]);
        const int d = resolver_nodo(args[2]);
        std::string nombre;
        Algoritmo alg = buscar_algoritmo(args.size() == 4 ? args[3] : "dijkstra", nombre);
        if (o < 0 || d < 0 || alg == nullptr) { std::cerr << "Argumentos no válidos.\n"; return 2; }
        return mostrar_ruta(datos::construir_grafo(), alg, nombre, o, d);
    }
    std::cerr << "Uso: programa [ruta ORIGEN DESTINO [ALGORITMO] | validar | experimento CARPETA]\n";
    return 2;
}
