// Grafo ponderado con representación de lista de adyacencia.
//
// Los vértices son enteros 0 .. n-1. Cada vértice puede tener un nombre
// opcional (por ejemplo, la capital de la provincia). El grafo puede ser no
// dirigido (por defecto, como la red vial del proyecto) o dirigido (necesario
// para probar pesos negativos en Bellman-Ford y Floyd-Warshall).
//
// Restricciones, pensadas para que las tres implementaciones compartan el mismo
// modelo:
//
// * No se permiten lazos (u == v) ni aristas repetidas entre el mismo par.
// * Los pesos deben ser números finitos. Se permiten pesos negativos: la clase
//   solo describe el grafo, y es cada algoritmo quien decide si los acepta.

#pragma once

#include <algorithm>
#include <cmath>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>

#include "grafos/consola.hpp"
#include <tuple>
#include <utility>
#include <vector>

namespace grafos {

// Par (vecino, peso) en la lista de adyacencia.
using Vecino = std::pair<int, double>;

// Arista (u, v, peso).
using Arista = std::tuple<int, int, double>;

// Grafo ponderado de n vértices guardado como lista de adyacencia.
//
// Notación usada en el informe: V = n_vertices() y E = n_aristas().
// En un grafo no dirigido, cada arista cuenta una sola vez en E
// aunque se guarde en las listas de sus dos extremos.
class Grafo {
public:
    // Lanza std::invalid_argument si n < 0 o si se dan nombres y su cantidad
    // no es n. Un vector de nombres vacío significa "sin nombres".
    explicit Grafo(int n, bool dirigido = false, std::vector<std::string> nombres = {})
        : dirigido_(dirigido), nombres_(std::move(nombres)) {
        if (n < 0) {
            throw std::invalid_argument("n debe ser un entero >= 0, se recibió " + std::to_string(n));
        }
        if (!nombres_.empty() && static_cast<int>(nombres_.size()) != n) {
            throw std::invalid_argument("se esperaban " + std::to_string(n) + " nombres y se recibieron " +
                                        std::to_string(nombres_.size()));
        }
        ady_.assign(static_cast<std::size_t>(n), {});
    }

    // ------------------------------------------------------------------
    // Tamaño
    // ------------------------------------------------------------------

    // V: cantidad de vértices.
    int n_vertices() const { return static_cast<int>(ady_.size()); }

    // E: cantidad de aristas (una por cada par no dirigido).
    int n_aristas() const { return static_cast<int>(pares_.size()); }

    bool dirigido() const { return dirigido_; }

    // Texto del tipo "Grafo(no dirigido, V=15, E=17)".
    std::string descripcion() const {
        return std::string("Grafo(") + (dirigido_ ? "dirigido" : "no dirigido") + ", V=" +
               std::to_string(n_vertices()) + ", E=" + std::to_string(n_aristas()) + ")";
    }

    // ------------------------------------------------------------------
    // Validación
    // ------------------------------------------------------------------

    // Lanza std::invalid_argument si u no es un vértice válido del grafo.
    void validar_nodo(int u) const {
        if (u < 0 || u >= n_vertices()) {
            throw std::invalid_argument("nodo " + std::to_string(u) + " fuera de rango; los nodos válidos son 0.." +
                                        std::to_string(n_vertices() - 1));
        }
    }

    // ------------------------------------------------------------------
    // Construcción
    // ------------------------------------------------------------------

    // Agrega la arista u - v (o u -> v si el grafo es dirigido).
    void agregar_arista(int u, int v, double peso) {
        validar_nodo(u);
        validar_nodo(v);
        if (u == v) {
            throw std::invalid_argument("no se permiten lazos (arista " + std::to_string(u) + " - " +
                                        std::to_string(u) + ")");
        }
        if (!std::isfinite(peso)) {
            throw std::invalid_argument("el peso debe ser un número finito");
        }
        const std::pair<int, int> clave = dirigido_ ? std::make_pair(u, v) : std::make_pair(std::min(u, v), std::max(u, v));
        if (pares_.count(clave) > 0) {
            throw std::invalid_argument("la arista " + std::to_string(u) + " - " + std::to_string(v) + " ya existe");
        }
        pares_.insert(clave);
        ady_[static_cast<std::size_t>(u)].emplace_back(v, peso);
        if (!dirigido_) {
            ady_[static_cast<std::size_t>(v)].emplace_back(u, peso);
        }
    }

    // ------------------------------------------------------------------
    // Consulta
    // ------------------------------------------------------------------

    // Lista de pares (vecino, peso) de u. Referencia constante: no se puede
    // modificar el grafo desde afuera.
    const std::vector<Vecino>& vecinos(int u) const {
        validar_nodo(u);
        return ady_[static_cast<std::size_t>(u)];
    }

    // Cada arista una sola vez como (u, v, peso).
    //
    // En un grafo no dirigido se entrega con u < v.
    std::vector<Arista> aristas() const {
        std::vector<Arista> resultado;
        for (int u = 0; u < n_vertices(); ++u) {
            for (const auto& [v, peso] : ady_[static_cast<std::size_t>(u)]) {
                if (dirigido_ || u < v) {
                    resultado.emplace_back(u, v, peso);
                }
            }
        }
        return resultado;
    }

    // true si alguna arista tiene peso estrictamente negativo.
    bool tiene_pesos_negativos() const {
        for (const auto& lista : ady_) {
            for (const auto& [v, peso] : lista) {
                if (peso < 0) {
                    return true;
                }
            }
        }
        return false;
    }

    // Nombre del vértice, o std::to_string(u) si el grafo no tiene nombres.
    std::string nombre(int u) const {
        validar_nodo(u);
        return nombres_.empty() ? std::to_string(u) : nombres_[static_cast<std::size_t>(u)];
    }

    // Matriz de adyacencia V x V.
    //
    // m[u][v] es el peso de la arista, infinito si no existe y 0 en la
    // diagonal. Útil para Floyd-Warshall y para comparar el uso de memoria de
    // ambas representaciones.
    std::vector<std::vector<double>> a_matriz() const {
        const auto n = static_cast<std::size_t>(n_vertices());
        constexpr double INF = std::numeric_limits<double>::infinity();
        std::vector<std::vector<double>> m(n, std::vector<double>(n, INF));
        for (std::size_t u = 0; u < n; ++u) {
            m[u][u] = 0;
        }
        for (const auto& [u, v, peso] : aristas()) {
            m[static_cast<std::size_t>(u)][static_cast<std::size_t>(v)] = peso;
            if (!dirigido_) {
                m[static_cast<std::size_t>(v)][static_cast<std::size_t>(u)] = peso;
            }
        }
        return m;
    }

private:
    bool dirigido_;
    std::vector<std::string> nombres_;
    std::vector<std::vector<Vecino>> ady_;
    std::set<std::pair<int, int>> pares_;
};

}  // namespace grafos
