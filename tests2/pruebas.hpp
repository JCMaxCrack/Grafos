// Pruebas del proyecto: grafo, datos de la red, generador, interfaz común y
// casos con respuesta conocida.
//
// Cada ejecutable de algoritmo (dijkstra, bellman_ford, floyd_warshall) llama a
// ejecutar() con su propia función. Se corre la parte común (grafo, datos,
// generador, interfaz) y los casos conocidos de ESE algoritmo.
//
// Hay dos bloques de casos conocidos:
//
// 1. "casos/es_correcto": comprueba que la tabla de respuestas esperadas es
//    correcta, contrastándola con el oráculo de fuerza bruta. Pasa siempre.
// 2. "casos/resuelve": ejecuta el algoritmo contra cada caso. Mientras los
//    algoritmos sean esqueletos (ALGORITMOS_SON_ESQUELETOS = true) se espera que
//    lancen NoImplementadoError y cuentan como "fallo esperado" (xfailed). Si
//    alguno pasara en ese estado, se marca como fallo para avisar que hay que
//    poner la constante en false.

#pragma once

#include <cmath>
#include <cstdint>
#include <exception>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <set>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "grafos2/datos_municipios.hpp"
#include "grafos2/algoritmos.hpp"
#include "grafos2/datos_santa_cruz.hpp"
#include "grafos2/generador.hpp"
#include "grafos2/grafo.hpp"
#include "tests2/casos_conocidos.hpp"
#include "tests2/oraculo.hpp"

namespace grafos::pruebas {

// true mientras los algoritmos sean esqueletos. Ya están implementados: false.
inline constexpr bool ALGORITMOS_SON_ESQUELETOS = false;

// ----------------------------------------------------------------------
// Mini marco de pruebas
// ----------------------------------------------------------------------
class FalloVerificacion : public std::runtime_error {
public:
    explicit FalloVerificacion(const std::string& mensaje) : std::runtime_error(mensaje) {}
};

#define VERIFICAR(condicion)                                                                      \
    do {                                                                                          \
        if (!(condicion)) {                                                                       \
            throw ::grafos::pruebas::FalloVerificacion(std::string(__FILE__) + ":" +              \
                                                       std::to_string(__LINE__) +                 \
                                                       ": falló: " #condicion);                   \
        }                                                                                         \
    } while (0)

// VERIFICAR_LANZA(Tipo, expresion): la expresión debe lanzar exactamente Tipo
// (o una clase derivada de Tipo).
#define VERIFICAR_LANZA(Tipo, ...)                                                                \
    do {                                                                                          \
        bool lanzo_esperada = false;                                                              \
        try {                                                                                     \
            (void)(__VA_ARGS__);                                                                  \
        } catch (const Tipo&) {                                                                   \
            lanzo_esperada = true;                                                                \
        }                                                                                         \
        if (!lanzo_esperada) {                                                                    \
            throw ::grafos::pruebas::FalloVerificacion(std::string(__FILE__) + ":" +              \
                                                       std::to_string(__LINE__) +                 \
                                                       ": no lanzó " #Tipo);                      \
        }                                                                                         \
    } while (0)

class Corredor {
public:
    int correctas = 0;
    int fallos = 0;
    int fallos_esperados = 0;

    // Prueba normal: debe terminar sin excepciones.
    void correr(const std::string& nombre, const std::function<void()>& prueba) {
        try {
            prueba();
            ++correctas;
        } catch (const std::exception& e) {
            registrar_fallo(nombre, e.what());
        }
    }

    // Prueba de fallo esperado estricto: debe lanzar NoImplementadoError.
    void correr_xfail(const std::string& nombre, const std::function<void()>& prueba) {
        try {
            prueba();
            registrar_fallo(nombre, "XPASS: la prueba pasó, pero se esperaba el esqueleto; "
                                    "poner ALGORITMOS_SON_ESQUELETOS en false");
        } catch (const NoImplementadoError&) {
            ++fallos_esperados;
        } catch (const std::exception& e) {
            registrar_fallo(nombre, e.what());
        }
    }

private:
    void registrar_fallo(const std::string& nombre, const std::string& motivo) {
        ++fallos;
        std::cout << "FALLO  " << nombre << "\n       " << motivo << "\n";
    }
};

namespace detalle {

inline Grafo triangulo_ponderado() {
    Grafo g(3);
    g.agregar_arista(0, 1, 1);
    g.agregar_arista(1, 2, 2);
    g.agregar_arista(0, 2, 5);
    return g;
}

inline bool contiene(const std::vector<Vecino>& lista, const Vecino& buscado) {
    for (const auto& v : lista) {
        if (v == buscado) {
            return true;
        }
    }
    return false;
}

}  // namespace detalle

// ----------------------------------------------------------------------
// Comprobaciones en tiempo de compilación
// ----------------------------------------------------------------------

// Los 3 algoritmos comparten la misma firma.
static_assert(std::is_same_v<decltype(&dijkstra), Algoritmo>);
static_assert(std::is_same_v<decltype(&bellman_ford), Algoritmo>);
static_assert(std::is_same_v<decltype(&floyd_warshall), Algoritmo>);
static_assert(std::is_same_v<decltype(&dijkstra), decltype(&bellman_ford)>);
static_assert(std::is_same_v<decltype(&bellman_ford), decltype(&floyd_warshall)>);

// El generador existe con su firma.
static_assert(std::is_same_v<decltype(&generar_grafo), Grafo (*)(int, double, std::uint64_t, int, int, bool)>);

// vecinos() entrega una referencia constante: el grafo no se puede modificar desde afuera.
static_assert(std::is_same_v<decltype(std::declval<const Grafo&>().vecinos(0)), const std::vector<Vecino>&>);

// ----------------------------------------------------------------------
// Grafo
// ----------------------------------------------------------------------
inline void pruebas_grafo(Corredor& c) {
    using detalle::INF;
    using detalle::contiene;
    using detalle::triangulo_ponderado;

    c.correr("grafo/tamano_no_dirigido_cuenta_cada_arista_una_vez", [] {
        Grafo g = triangulo_ponderado();
        VERIFICAR(g.n_vertices() == 3);
        VERIFICAR(g.n_aristas() == 3);
        VERIFICAR(g.descripcion() == "Grafo(no dirigido, V=3, E=3)");
    });

    c.correr("grafo/no_dirigido_guarda_ambos_sentidos", [] {
        Grafo g = triangulo_ponderado();
        VERIFICAR(contiene(g.vecinos(0), {1, 1}));
        VERIFICAR(contiene(g.vecinos(1), {0, 1}));
    });

    c.correr("grafo/dirigido_guarda_un_solo_sentido", [] {
        Grafo g(2, true);
        g.agregar_arista(0, 1, 4);
        VERIFICAR((g.vecinos(0) == std::vector<Vecino>{{1, 4}}));
        VERIFICAR(g.vecinos(1).empty());
        VERIFICAR(g.n_aristas() == 1);
        VERIFICAR(g.descripcion() == "Grafo(dirigido, V=2, E=1)");
    });

    c.correr("grafo/dirigido_permite_ambos_sentidos_como_aristas_distintas", [] {
        Grafo g(2, true);
        g.agregar_arista(0, 1, 4);
        g.agregar_arista(1, 0, 9);
        VERIFICAR(g.n_aristas() == 2);
    });

    c.correr("grafo/aristas_se_entregan_una_vez", [] {
        auto aristas = triangulo_ponderado().aristas();
        std::sort(aristas.begin(), aristas.end());
        const std::vector<Arista> esperado = {{0, 1, 1}, {0, 2, 5}, {1, 2, 2}};
        VERIFICAR(aristas == esperado);
    });

    for (int u : {-1, 3, 99}) {
        c.correr("grafo/nodo_fuera_de_rango[" + std::to_string(u) + "]", [u] {
            Grafo g = triangulo_ponderado();
            VERIFICAR_LANZA(std::invalid_argument, g.validar_nodo(u));
            VERIFICAR_LANZA(std::invalid_argument, g.agregar_arista(0, u, 1));
            VERIFICAR_LANZA(std::invalid_argument, g.vecinos(u));
            VERIFICAR_LANZA(std::invalid_argument, g.nombre(u));
        });
    }

    c.correr("grafo/rechaza_lazos", [] {
        Grafo g(2);
        VERIFICAR_LANZA(std::invalid_argument, g.agregar_arista(1, 1, 3));
    });

    c.correr("grafo/rechaza_aristas_repetidas_en_cualquier_orden", [] {
        Grafo g(2);
        g.agregar_arista(0, 1, 3);
        VERIFICAR_LANZA(std::invalid_argument, g.agregar_arista(0, 1, 4));
        VERIFICAR_LANZA(std::invalid_argument, g.agregar_arista(1, 0, 4));
    });

    const std::vector<std::pair<std::string, double>> pesos_invalidos = {
        {"inf", INF}, {"-inf", -INF}, {"nan", std::numeric_limits<double>::quiet_NaN()}};
    for (const auto& [etiqueta, peso] : pesos_invalidos) {
        c.correr("grafo/rechaza_pesos_invalidos[" + etiqueta + "]", [peso = peso] {
            Grafo g(2);
            VERIFICAR_LANZA(std::invalid_argument, g.agregar_arista(0, 1, peso));
        });
    }

    c.correr("grafo/acepta_pesos_negativos_y_cero", [] {
        Grafo g(3, true);
        g.agregar_arista(0, 1, -2);
        g.agregar_arista(1, 2, 0);
        VERIFICAR(g.tiene_pesos_negativos());
        VERIFICAR(!triangulo_ponderado().tiene_pesos_negativos());
    });

    c.correr("grafo/n_invalido", [] { VERIFICAR_LANZA(std::invalid_argument, Grafo(-1)); });

    c.correr("grafo/grafo_vacio_es_valido", [] {
        Grafo g(0);
        VERIFICAR(g.n_vertices() == 0 && g.n_aristas() == 0);
        VERIFICAR(g.aristas().empty());
        VERIFICAR(g.a_matriz().empty());
    });

    c.correr("grafo/nombres", [] {
        Grafo g(2, false, {"A", "B"});
        VERIFICAR(g.nombre(1) == "B");
        VERIFICAR(Grafo(2).nombre(1) == "1");
        VERIFICAR_LANZA(std::invalid_argument, Grafo(2, false, {"solo uno"}));
    });

    c.correr("grafo/matriz_no_dirigida_es_simetrica", [] {
        const std::vector<std::vector<double>> esperado = {{0, 1, 5}, {1, 0, 2}, {5, 2, 0}};
        VERIFICAR(triangulo_ponderado().a_matriz() == esperado);
        const std::vector<std::vector<double>> dos_nodos = {{0, INF}, {INF, 0}};
        VERIFICAR(Grafo(2).a_matriz() == dos_nodos);
    });

    c.correr("grafo/matriz_dirigida_no_es_simetrica", [] {
        Grafo g(2, true);
        g.agregar_arista(0, 1, 4);
        const std::vector<std::vector<double>> esperado = {{0, 4}, {INF, 0}};
        VERIFICAR(g.a_matriz() == esperado);
    });
}

// ----------------------------------------------------------------------
// Datos de la red de Santa Cruz (docs/grafo_provincias_santa_cruz.png)
// ----------------------------------------------------------------------
inline void pruebas_datos(Corredor& c) {
    c.correr("datos/tamano_del_grafo", [] {
        Grafo g = datos::construir_grafo();
        VERIFICAR(g.n_vertices() == 15);
        VERIFICAR(g.n_aristas() == 17);
        VERIFICAR(!g.dirigido());
    });

    c.correr("datos/indices_consecutivos_y_nombres_unicos", [] {
        VERIFICAR(datos::NODOS.size() == 15);
        std::set<std::string> capitales;
        std::set<std::string> provincias;
        for (std::size_t i = 0; i < datos::NODOS.size(); ++i) {
            VERIFICAR(datos::NODOS[i].indice == static_cast<int>(i));
            capitales.insert(datos::NODOS[i].capital);
            provincias.insert(datos::NODOS[i].provincia);
        }
        VERIFICAR(capitales.size() == 15);
        VERIFICAR(provincias.size() == 15);
    });

    c.correr("datos/pesos_positivos", [] {
        for (const auto& arista : datos::ARISTAS) {
            VERIFICAR(arista.km > 0);
        }
        VERIFICAR(!datos::construir_grafo().tiene_pesos_negativos());
    });

    c.correr("datos/es_conexo", [] {
        Grafo g = datos::construir_grafo();
        std::set<int> visto = {0};
        std::queue<int> cola;
        cola.push(0);
        while (!cola.empty()) {
            const int u = cola.front();
            cola.pop();
            for (const auto& [v, peso] : g.vecinos(u)) {
                (void)peso;
                if (visto.insert(v).second) {
                    cola.push(v);
                }
            }
        }
        VERIFICAR(visto.size() == 15);
    });

    c.correr("datos/aristas_del_grafo_de_la_fase_1", [] {
        // Cada arista rotulada en la figura, con su distancia.
        using Par = std::set<std::string>;
        const std::map<Par, int> esperado = {
            {{"Santa Cruz de la Sierra", "Warnes"}, 30},
            {{"Santa Cruz de la Sierra", "San Ignacio de Velasco"}, 475},
            {{"Santa Cruz de la Sierra", "San José de Chiquitos"}, 330},
            {{"Santa Cruz de la Sierra", "Portachuelo"}, 71},
            {{"Santa Cruz de la Sierra", "Lagunillas"}, 279},
            {{"Santa Cruz de la Sierra", "Samaipata"}, 110},
            {{"Santa Cruz de la Sierra", "Concepción"}, 329},
            {{"Santa Cruz de la Sierra", "Ascensión de Guarayos"}, 333},
            {{"Warnes", "Montero"}, 22},
            {{"San Ignacio de Velasco", "San José de Chiquitos"}, 216},
            {{"San Ignacio de Velasco", "Concepción"}, 146},
            {{"San Ignacio de Velasco", "San Matías"}, 341},
            {{"Buena Vista", "Portachuelo"}, 31},
            {{"San José de Chiquitos", "Puerto Suárez"}, 420},
            {{"Portachuelo", "Montero"}, 19},
            {{"Vallegrande", "Samaipata"}, 78},
            {{"Samaipata", "Comarapa"}, 95},
        };
        const auto nombres = datos::nombres();
        std::map<Par, int> real;
        for (const auto& [u, v, km] : datos::construir_grafo().aristas()) {
            real[{nombres[static_cast<std::size_t>(u)], nombres[static_cast<std::size_t>(v)]}] = static_cast<int>(km);
        }
        VERIFICAR(real == esperado);
    });

    c.correr("datos/grafo_de_municipios", [] {
        const Grafo g = datos::construir_grafo_municipios();
        VERIFICAR(g.n_vertices() == 55);
        VERIFICAR(g.n_aristas() == 62);
    });

    c.correr("datos/provincias_coinciden_con_municipios", [] {
        // Cada arista provincial mide lo mismo que la ruta más corta municipal.
        // Los índices de provincias y municipios son distintos en esta versión
        // (ambos van en orden alfabético), así que se cruzan por nombre.
        const Grafo g = datos::construir_grafo_municipios();
        const auto indice_municipio = [](const std::string& nombre) {
            for (const auto& m : datos::MUNICIPIOS) {
                if (m.capital == nombre) return m.indice;
            }
            return -1;
        };
        for (const auto& a : datos::ARISTAS) {
            const int u = indice_municipio(datos::NODOS[static_cast<std::size_t>(a.u)].capital);
            const int v = indice_municipio(datos::NODOS[static_cast<std::size_t>(a.v)].capital);
            VERIFICAR(u >= 0 && v >= 0);
            VERIFICAR(caminos_optimos(g, u, v).first == a.km);
        }
    });

    c.correr("datos/indice_de", [] {
        // Orden alfabético por capital: Guarayos queda primero y Santa Cruz en el 12.
        VERIFICAR(datos::indice_de("Ascensión de Guarayos") == 0);
        VERIFICAR(datos::indice_de("Santa Cruz de la Sierra") == 12);
        VERIFICAR(datos::indice_de("Warnes") == 14);
        VERIFICAR_LANZA(std::invalid_argument, datos::indice_de("Cochabamba"));
    });
}

// ----------------------------------------------------------------------
// Generador
// ----------------------------------------------------------------------
// true si hay un camino de origen a destino (búsqueda en anchura, independiente de los algoritmos).
inline bool alcanzable(const Grafo& g, int origen, int destino) {
    std::vector<char> visto(static_cast<std::size_t>(g.n_vertices()), 0);
    std::queue<int> cola;
    cola.push(origen);
    visto[static_cast<std::size_t>(origen)] = 1;
    while (!cola.empty()) {
        const int u = cola.front();
        cola.pop();
        if (u == destino) return true;
        for (const auto& [v, peso] : g.vecinos(u)) {
            (void)peso;
            if (!visto[static_cast<std::size_t>(v)]) {
                visto[static_cast<std::size_t>(v)] = 1;
                cola.push(v);
            }
        }
    }
    return false;
}

inline void pruebas_generador(Corredor& c) {
    c.correr("generador/tamano_y_conexion", [] {
        for (const double densidad : {0.0, 0.3, 1.0}) {
            Grafo g = generar_grafo(12, densidad, 7);
            VERIFICAR(g.n_vertices() == 12);
            VERIFICAR(g.n_aristas() >= 11);
            for (int v = 1; v < 12; ++v) {
                VERIFICAR(alcanzable(g, 0, v));  // conexo
            }
        }
        VERIFICAR(generar_grafo(12, 1.0, 7).n_aristas() == 66);
        VERIFICAR(generar_grafo(1, 0.5, 7).n_aristas() == 0);
    });
    c.correr("generador/es_reproducible", [] {
        const Grafo a = generar_grafo(40, 0.2, 99);
        const Grafo b = generar_grafo(40, 0.2, 99);
        const Grafo otra = generar_grafo(40, 0.2, 100);
        VERIFICAR(a.aristas() == b.aristas());
        VERIFICAR(a.aristas() != otra.aristas());
    });
    c.correr("generador/pesos_en_rango", [] {
        for (const auto& [u, v, peso] : generar_grafo(30, 0.5, 3, 5, 9).aristas()) {
            (void)u;
            (void)v;
            VERIFICAR(peso >= 5 && peso <= 9);
        }
    });
    c.correr("generador/dirigido_fuertemente_conexo", [] {
        Grafo g = generar_grafo(15, 0.1, 5, 1, 10, true);
        VERIFICAR(g.dirigido());
        for (int v = 1; v < 15; ++v) {
            VERIFICAR(alcanzable(g, 0, v));
            VERIFICAR(alcanzable(g, v, 0));
        }
    });
    c.correr("generador/rechaza_parametros_invalidos", [] {
        const auto lanza = [](auto f) {
            try {
                f();
            } catch (const std::invalid_argument&) {
                return true;
            }
            return false;
        };
        VERIFICAR(lanza([] { generar_grafo(0, 0.5, 1); }));
        VERIFICAR(lanza([] { generar_grafo(5, 1.5, 1); }));
        VERIFICAR(lanza([] { generar_grafo(5, 0.5, 1, 9, 1); }));
    });
}

// ----------------------------------------------------------------------
// Grafos aleatorios pequeños contra el oráculo exhaustivo
// ----------------------------------------------------------------------
inline void pruebas_aleatorias(Corredor& c, const std::string& nombre, Algoritmo algoritmo) {
    c.correr("aleatorios/coincide_con_el_oraculo[" + nombre + "]", [algoritmo] {
        for (int semilla = 1; semilla <= 120; ++semilla) {
            const int n = 2 + semilla % 7;
            const double densidad = (semilla % 3 == 0) ? 1.0 : (semilla % 3 == 1 ? 0.3 : 0.6);
            const Grafo g = generar_grafo(n, densidad, static_cast<std::uint64_t>(semilla), 1, 20);
            for (int o = 0; o < n; ++o) {
                for (int d = 0; d < n; ++d) {
                    const auto [dist, ruta] = algoritmo(g, o, d);
                    VERIFICAR(dist == caminos_optimos(g, o, d).first);
                    VERIFICAR(ruta.front() == o && ruta.back() == d);
                    VERIFICAR(longitud_ruta(g, ruta) == dist);
                }
            }
        }
    });
}

// ----------------------------------------------------------------------
// Interfaz común de los algoritmos (la firma se comprueba al compilar)
// ----------------------------------------------------------------------
inline void pruebas_interfaz(Corredor& c, const std::string& nombre, Algoritmo algoritmo) {
    c.correr("interfaz/se_puede_llamar_con_el_grafo_real[" + nombre + "]", [algoritmo] {
        // Mientras el algoritmo sea un esqueleto lanza NoImplementadoError; ya
        // implementado, debe devolver {distancia, ruta}. Ambos estados son
        // válidos para esta prueba.
        Grafo grafo = datos::construir_grafo();
        Resultado resultado;
        try {
            resultado = algoritmo(grafo, datos::indice_de("Santa Cruz de la Sierra"), datos::indice_de("Montero"));
        } catch (const NoImplementadoError&) {
            return;
        }
        VERIFICAR(resultado.first == 52);
        VERIFICAR(!resultado.second.empty());
    });
}

// ----------------------------------------------------------------------
// Casos con respuesta conocida
// ----------------------------------------------------------------------
namespace detalle {

// El algoritmo debe lanzar el error indicado y no otro.
inline void verificar_error(TipoError esperado, Algoritmo algoritmo, const Grafo& grafo, int origen, int destino) {
    try {
        algoritmo(grafo, origen, destino);
    } catch (const PesoNegativoError&) {
        VERIFICAR(esperado == TipoError::PesoNegativo);
        return;
    } catch (const CicloNegativoError&) {
        VERIFICAR(esperado == TipoError::CicloNegativo);
        return;
    }
    throw FalloVerificacion("el algoritmo no lanzó la excepción esperada");
}

inline void resolver_caso(const std::string& nombre, Algoritmo algoritmo, const Caso& caso) {
    Grafo grafo = caso.construir();
    const auto error = caso.errores.find(nombre);
    if (error != caso.errores.end()) {
        verificar_error(error->second, algoritmo, grafo, caso.origen, caso.destino);
        return;
    }
    VERIFICAR(caso.distancia.has_value());
    const Resultado resultado = algoritmo(grafo, caso.origen, caso.destino);
    VERIFICAR(resultado.first == *caso.distancia);
    VERIFICAR(resultado.second == caso.ruta);
}

// La respuesta esperada coincide con la búsqueda exhaustiva independiente.
inline void verificar_caso_es_correcto(const Caso& caso) {
    Grafo grafo = caso.construir();
    grafo.validar_nodo(caso.origen);
    grafo.validar_nodo(caso.destino);

    if (!caso.distancia.has_value()) {
        // Sin distancia definida: debe existir un error esperado para los 3.
        VERIFICAR(caso.ruta.empty());
        std::set<std::string> con_error;
        for (const auto& [nombre, tipo] : caso.errores) {
            (void)tipo;
            con_error.insert(nombre);
        }
        const std::set<std::string> todos(NOMBRES_ALGORITMOS.begin(), NOMBRES_ALGORITMOS.end());
        VERIFICAR(con_error == todos);
        return;
    }

    const auto [mejor, rutas] = caminos_optimos(grafo, caso.origen, caso.destino);
    VERIFICAR(mejor == *caso.distancia);
    VERIFICAR(rutas.size() <= 1);  // un empate entre rutas óptimas haría que la ruta esperada no fuera única
    const std::vector<int> unica = rutas.empty() ? std::vector<int>{} : rutas[0];
    VERIFICAR(unica == caso.ruta);

    if (!caso.ruta.empty()) {
        VERIFICAR(caso.ruta.front() == caso.origen && caso.ruta.back() == caso.destino);
        VERIFICAR(longitud_ruta(grafo, caso.ruta) == *caso.distancia);
    } else {
        VERIFICAR(std::isinf(*caso.distancia));
    }
}

}  // namespace detalle

inline void pruebas_casos(Corredor& c, const std::string& nombre, Algoritmo algoritmo) {
    c.correr("casos/nombres_de_casos_son_unicos", [] {
        std::set<std::string> nombres;
        for (const auto& caso : casos()) {
            nombres.insert(caso.nombre);
        }
        VERIFICAR(nombres.size() == casos().size());
    });

    for (const auto& caso : casos()) {
        c.correr("casos/es_correcto[" + caso.nombre + "]", [&caso] { detalle::verificar_caso_es_correcto(caso); });
    }

    for (const auto& caso : casos()) {
        c.correr("casos/errores_esperados_son_de_algoritmos_existentes[" + caso.nombre + "]", [&caso] {
            const std::set<std::string> todos(NOMBRES_ALGORITMOS.begin(), NOMBRES_ALGORITMOS.end());
            for (const auto& [clave, tipo] : caso.errores) {
                (void)tipo;
                VERIFICAR(todos.count(clave) == 1);
            }
        });
    }

    for (const auto& caso : casos()) {
        const std::string etiqueta = "casos/resuelve[" + nombre + "][" + caso.nombre + "]";
        const auto prueba = [&caso, &nombre, algoritmo] { detalle::resolver_caso(nombre, algoritmo, caso); };
        if (ALGORITMOS_SON_ESQUELETOS) {
            c.correr_xfail(etiqueta, prueba);
        } else {
            c.correr(etiqueta, prueba);
        }
    }
}

// ----------------------------------------------------------------------
// Punto de entrada de cada ejecutable
// ----------------------------------------------------------------------

// Corre todas las pruebas para un algoritmo. Devuelve 0 si no hubo fallos
// (los "fallos esperados" no cuentan), 1 en caso contrario.
inline int ejecutar(const std::string& nombre, Algoritmo algoritmo) {
    Corredor c;
    pruebas_grafo(c);
    pruebas_datos(c);
    pruebas_generador(c);
    pruebas_interfaz(c, nombre, algoritmo);
    pruebas_casos(c, nombre, algoritmo);
    pruebas_aleatorias(c, nombre, algoritmo);

    std::cout << nombre << ": " << c.correctas << " correctas, " << c.fallos_esperados
              << " en fallo esperado (xfailed), " << c.fallos << " fallos\n";
    return c.fallos == 0 ? 0 : 1;
}

}  // namespace grafos::pruebas
