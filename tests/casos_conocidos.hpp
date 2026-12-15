// Casos de prueba con respuesta conocida, compartidos por los 3 algoritmos.
//
// Cada caso fija el grafo, el par origen-destino y la respuesta esperada
// {distancia, ruta}. Las respuestas se derivaron a mano y se contrastan con
// un oráculo de fuerza bruta (tests/oraculo.hpp) en tests/pruebas.hpp.
//
// En ningún caso hay empates entre rutas óptimas, por lo que la ruta esperada es
// única y se puede comparar exacta.
//
// Convención de la respuesta:
//
// * distancia == nullopt: la distancia no está definida (ciclo negativo).
// * distancia == infinito y ruta vacía: no hay conexión.
// * errores: excepción que debe lanzar cada algoritmo que NO devuelve
//   respuesta en ese caso (clave = nombre en NOMBRES_ALGORITMOS).

#pragma once

#include <functional>
#include <limits>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "grafos/datos_santa_cruz.hpp"
#include "grafos/grafo.hpp"

namespace grafos::pruebas {

// Excepción que debe lanzar un algoritmo en un caso dado.
enum class TipoError { PesoNegativo, CicloNegativo };

struct Caso {
    std::string nombre;
    std::string descripcion;
    std::function<Grafo()> construir;
    int origen;
    int destino;
    std::optional<double> distancia;
    std::vector<int> ruta;
    std::map<std::string, TipoError> errores;
};

namespace detalle {

constexpr double INF = std::numeric_limits<double>::infinity();

// ----------------------------------------------------------------------
// Constructores de grafos
// ----------------------------------------------------------------------

// Red de Santa Cruz más un nodo 15 sin ninguna arista (solo para pruebas).
inline Grafo red_con_nodo_aislado() {
    auto nombres = datos::nombres();
    nombres.push_back("Nodo aislado (prueba)");
    Grafo g(16, false, nombres);
    for (const auto& [u, v, km] : datos::construir_grafo().aristas()) {
        g.agregar_arista(u, v, km);
    }
    return g;
}

// 0-1 (1), 1-2 (1), 0-2 (5): el camino directo 0-2 NO es el mejor.
inline Grafo triangulo() {
    Grafo g(3);
    g.agregar_arista(0, 1, 1);
    g.agregar_arista(1, 2, 1);
    g.agregar_arista(0, 2, 5);
    return g;
}

// Componentes {0,1} y {2,3} sin conexión entre ellas.
inline Grafo dos_componentes() {
    Grafo g(4);
    g.agregar_arista(0, 1, 7);
    g.agregar_arista(2, 3, 2);
    return g;
}

// Cadena dirigida 0 -> 1 -> 2: se puede ir hacia adelante, no hacia atrás.
inline Grafo dirigido_asimetrico() {
    Grafo g(3, true);
    g.agregar_arista(0, 1, 3);
    g.agregar_arista(1, 2, 4);
    return g;
}

inline Grafo un_solo_nodo() { return Grafo(1); }

// Dirigido: 0->1 (4), 0->2 (5), 2->1 (-3). El mejor 0->1 es 5 + (-3) = 2.
inline Grafo arista_negativa_sin_ciclo() {
    Grafo g(3, true);
    g.agregar_arista(0, 1, 4);
    g.agregar_arista(0, 2, 5);
    g.agregar_arista(2, 1, -3);
    return g;
}

// Dirigido: 0->1 (1), 1->2 (-2), 2->1 (-2), 2->3 (1). El ciclo 1<->2 vale -4.
inline Grafo ciclo_negativo_alcanzable() {
    Grafo g(4, true);
    g.agregar_arista(0, 1, 1);
    g.agregar_arista(1, 2, -2);
    g.agregar_arista(2, 1, -2);
    g.agregar_arista(2, 3, 1);
    return g;
}

// Dirigido: 0->1 (5) y, aparte, el ciclo negativo 2<->3 que 0 no puede alcanzar.
inline Grafo ciclo_negativo_inalcanzable() {
    Grafo g(4, true);
    g.agregar_arista(0, 1, 5);
    g.agregar_arista(2, 3, -1);
    g.agregar_arista(3, 2, -1);
    return g;
}

// No dirigido con 0-1 (-1): ir y volver por ella es un ciclo negativo.
inline Grafo arista_negativa_no_dirigida() {
    Grafo g(2);
    g.agregar_arista(0, 1, -1);
    return g;
}

}  // namespace detalle

// Los casos se construyen una sola vez, la primera vez que se piden.
inline const std::vector<Caso>& casos() {
    using datos::construir_grafo;
    using datos::indice_de;
    using detalle::INF;

    static const std::vector<Caso> CASOS = [] {
        const int SC = indice_de("Santa Cruz de la Sierra");
        const int MONTERO = indice_de("Montero");
        const int SAN_IGNACIO = indice_de("San Ignacio de Velasco");
        const int CONCEPCION = indice_de("Concepción");
        const int SAN_JOSE = indice_de("San José de Chiquitos");
        const int PUERTO_SUAREZ = indice_de("Puerto Suárez");
        const int SAN_MATIAS = indice_de("San Matías");
        const int PORTACHUELO = indice_de("Portachuelo");
        const int WARNES = indice_de("Warnes");
        const int BUENA_VISTA = indice_de("Buena Vista");
        const int SAMAIPATA = indice_de("Samaipata");
        const int COMARAPA = indice_de("Comarapa");
        const int VALLEGRANDE = indice_de("Vallegrande");
        const int GUARAYOS = indice_de("Ascensión de Guarayos");

        const std::map<std::string, TipoError> NEG_DIJKSTRA = {{"dijkstra", TipoError::PesoNegativo}};
        const std::map<std::string, TipoError> CICLO_EN_LOS_TRES = {
            {"dijkstra", TipoError::PesoNegativo},
            {"bellman_ford", TipoError::CicloNegativo},
            {"floyd_warshall", TipoError::CicloNegativo},
        };

        return std::vector<Caso>{
            // --- Red real de Santa Cruz ---------------------------------------
            {"sc_montero",
             "Santa Cruz -> Montero: 30 + 22 por Warnes le gana a 73 + 19 por Portachuelo.",
             construir_grafo, SC, MONTERO, 52, {SC, WARNES, MONTERO}, {}},
            {"sc_san_ignacio",
             "Santa Cruz -> San Ignacio: la arista directa (370) es la mejor opción.",
             construir_grafo, SC, SAN_IGNACIO, 370, {SC, SAN_IGNACIO}, {}},
            {"concepcion_san_jose",
             "Concepción -> San José: 171 + 207 por San Ignacio, no 290 + 266 por Santa Cruz.",
             construir_grafo, CONCEPCION, SAN_JOSE, 378, {CONCEPCION, SAN_IGNACIO, SAN_JOSE}, {}},
            {"puerto_suarez_san_matias",
             "Puerto Suárez -> San Matías: 365 + 207 + 301, tres tramos.",
             construir_grafo, PUERTO_SUAREZ, SAN_MATIAS, 873,
             {PUERTO_SUAREZ, SAN_JOSE, SAN_IGNACIO, SAN_MATIAS}, {}},
            {"sc_portachuelo_atajo",
             "Santa Cruz -> Portachuelo: la arista directa vale 73, pero 30 + 22 + 19 = 71 "
             "por Warnes y Montero es más corta.",
             construir_grafo, SC, PORTACHUELO, 71, {SC, WARNES, MONTERO, PORTACHUELO}, {}},
            {"warnes_portachuelo",
             "Warnes -> Portachuelo: 22 + 19 por Montero, no 30 + 73 por Santa Cruz.",
             construir_grafo, WARNES, PORTACHUELO, 41, {WARNES, MONTERO, PORTACHUELO}, {}},
            {"buena_vista_samaipata",
             "Buena Vista -> Samaipata: ruta de 5 tramos que usa el atajo de Portachuelo.",
             construir_grafo, BUENA_VISTA, SAMAIPATA, 222,
             {BUENA_VISTA, PORTACHUELO, MONTERO, WARNES, SC, SAMAIPATA}, {}},
            {"comarapa_vallegrande",
             "Comarapa -> Vallegrande: ambos cuelgan de Samaipata (120 + 119).",
             construir_grafo, COMARAPA, VALLEGRANDE, 239, {COMARAPA, SAMAIPATA, VALLEGRANDE}, {}},
            {"san_jose_concepcion_inversa",
             "San José -> Concepción: el grafo es no dirigido, la distancia es simétrica (378).",
             construir_grafo, SAN_JOSE, CONCEPCION, 378, {SAN_JOSE, SAN_IGNACIO, CONCEPCION}, {}},
            {"san_matias_guarayos_par_mas_lejano",
             "San Matías -> Guarayos: 301 + 370 + 296 = 967, el par más distante de la red.",
             construir_grafo, SAN_MATIAS, GUARAYOS, 967, {SAN_MATIAS, SAN_IGNACIO, SC, GUARAYOS}, {}},
            {"origen_igual_destino",
             "Origen = destino: distancia 0 y ruta de un solo nodo.",
             construir_grafo, SC, SC, 0, {SC}, {}},
            // --- Casos límite ---------------------------------------------------
            {"nodo_aislado_como_destino",
             "Red de Santa Cruz más un nodo 15 aislado: Santa Cruz -> nodo aislado, sin conexión.",
             detalle::red_con_nodo_aislado, SC, 15, INF, {}, {}},
            {"nodo_aislado_como_origen",
             "Desde el nodo aislado hacia Santa Cruz tampoco hay conexión.",
             detalle::red_con_nodo_aislado, 15, SC, INF, {}, {}},
            {"nodo_aislado_a_si_mismo",
             "Un nodo aislado hacia sí mismo: distancia 0 aunque no tenga aristas.",
             detalle::red_con_nodo_aislado, 15, 15, 0, {15}, {}},
            {"grafo_de_un_solo_nodo",
             "Grafo mínimo de un solo nodo, origen = destino.",
             detalle::un_solo_nodo, 0, 0, 0, {0}, {}},
            {"dos_componentes",
             "Dos componentes separadas: 0 no llega a 3.",
             detalle::dos_componentes, 0, 3, INF, {}, {}},
            {"triangulo_gana_el_desvio",
             "0-2 directo vale 5, pero 0-1-2 vale 2.",
             detalle::triangulo, 0, 2, 2, {0, 1, 2}, {}},
            {"dirigido_hacia_adelante",
             "Grafo dirigido: 0 -> 2 recorre la cadena (3 + 4 = 7).",
             detalle::dirigido_asimetrico, 0, 2, 7, {0, 1, 2}, {}},
            {"dirigido_hacia_atras",
             "Grafo dirigido: 2 -> 0 no existe, las aristas solo van hacia adelante.",
             detalle::dirigido_asimetrico, 2, 0, INF, {}, {}},
            // --- Pesos negativos (solo Bellman-Ford y Floyd-Warshall) -------------
            {"arista_negativa_sin_ciclo",
             "0 -> 1: el desvío 5 + (-3) = 2 vence a la arista directa de 4. "
             "Dijkstra no aplica (rechaza pesos negativos).",
             detalle::arista_negativa_sin_ciclo, 0, 1, 2, {0, 2, 1}, NEG_DIJKSTRA},
            {"ciclo_negativo_alcanzable",
             "El ciclo 1 <-> 2 (-4) está en el camino 0 -> 3: la distancia no está definida.",
             detalle::ciclo_negativo_alcanzable, 0, 3, std::nullopt, {}, CICLO_EN_LOS_TRES},
            {"ciclo_negativo_inalcanzable",
             "Hay un ciclo negativo, pero 0 no puede llegar a él: 0 -> 1 vale 5 y está bien definida.",
             detalle::ciclo_negativo_inalcanzable, 0, 1, 5, {0, 1}, NEG_DIJKSTRA},
            {"arista_negativa_no_dirigida",
             "No dirigido, 0-1 = -1: ir y volver es un ciclo negativo, no hay mínimo.",
             detalle::arista_negativa_no_dirigida, 0, 1, std::nullopt, {}, CICLO_EN_LOS_TRES},
        };
    }();
    return CASOS;
}

}  // namespace grafos::pruebas
