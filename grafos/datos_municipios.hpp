// Red vial simplificada de 55 municipios del departamento de Santa Cruz.
// Pesos ESTIMADOS: distancia en línea recta entre coordenadas aproximadas x 1.25,
// salvo 4 aristas tomadas del grafo de provincias. No son distancias viales oficiales.
// No incluye Charagua Iyambae (autonomía indígena).

#pragma once

#include <string>
#include <vector>

#include "grafos/grafo.hpp"
#include "grafos/datos_santa_cruz.hpp"

namespace grafos::datos {

// (índice, municipio, provincia)
inline const std::vector<Nodo> MUNICIPIOS = {
    {0, "Santa Cruz de la Sierra", "Andrés Ibáñez"},
    {1, "Warnes", "Warnes"},
    {2, "San Ignacio de Velasco", "Velasco"},
    {3, "Buena Vista", "Ichilo"},
    {4, "San José de Chiquitos", "Chiquitos"},
    {5, "Portachuelo", "Sara"},
    {6, "Lagunillas", "Cordillera"},
    {7, "Vallegrande", "Vallegrande"},
    {8, "Samaipata", "Florida"},
    {9, "Montero", "Obispo Santistevan"},
    {10, "Concepción", "Ñuflo de Chávez"},
    {11, "San Matías", "Ángel Sandoval"},
    {12, "Comarapa", "Caballero"},
    {13, "Puerto Suárez", "Germán Busch"},
    {14, "Ascensión de Guarayos", "Guarayos"},
    {15, "Cotoca", "Andrés Ibáñez"},
    {16, "Porongo", "Andrés Ibáñez"},
    {17, "La Guardia", "Andrés Ibáñez"},
    {18, "El Torno", "Andrés Ibáñez"},
    {19, "Okinawa Uno", "Warnes"},
    {20, "San Miguel de Velasco", "Velasco"},
    {21, "San Rafael de Velasco", "Velasco"},
    {22, "San Carlos", "Ichilo"},
    {23, "Yapacaní", "Ichilo"},
    {24, "San Juan de Yapacaní", "Ichilo"},
    {25, "Pailón", "Chiquitos"},
    {26, "Roboré", "Chiquitos"},
    {27, "Santa Rosa del Sara", "Sara"},
    {28, "Colpa Bélgica", "Sara"},
    {29, "Cabezas", "Cordillera"},
    {30, "Gutiérrez", "Cordillera"},
    {31, "Camiri", "Cordillera"},
    {32, "Cuevo", "Cordillera"},
    {33, "Boyuibe", "Cordillera"},
    {34, "El Trigal", "Vallegrande"},
    {35, "Moro Moro", "Vallegrande"},
    {36, "Postrer Valle", "Vallegrande"},
    {37, "Pucará", "Vallegrande"},
    {38, "Pampa Grande", "Florida"},
    {39, "Mairana", "Florida"},
    {40, "Quirusillas", "Florida"},
    {41, "General Saavedra", "Obispo Santistevan"},
    {42, "Mineros", "Obispo Santistevan"},
    {43, "Fernández Alonso", "Obispo Santistevan"},
    {44, "San Pedro", "Obispo Santistevan"},
    {45, "San Javier", "Ñuflo de Chávez"},
    {46, "San Ramón", "Ñuflo de Chávez"},
    {47, "San Julián", "Ñuflo de Chávez"},
    {48, "San Antonio de Lomerío", "Ñuflo de Chávez"},
    {49, "Cuatro Cañadas", "Ñuflo de Chávez"},
    {50, "Saipina", "Caballero"},
    {51, "Puerto Quijarro", "Germán Busch"},
    {52, "El Carmen Rivero Tórrez", "Germán Busch"},
    {53, "Urubichá", "Guarayos"},
    {54, "El Puente", "Guarayos"},
};

// (nodo u, nodo v, kilómetros)
inline const std::vector<AristaDato> ARISTAS_MUNICIPIOS = {
    {0, 1, 30},
    {0, 15, 18},
    {0, 16, 21},
    {0, 17, 24},
    {1, 9, 22},
    {1, 19, 55},
    {1, 28, 10},
    {2, 10, 146},
    {2, 11, 341},
    {2, 20, 45},
    {2, 21, 69},
    {3, 5, 31},
    {3, 22, 11},
    {4, 21, 147},
    {4, 25, 263},
    {4, 26, 146},
    {5, 9, 19},
    {5, 27, 43},
    {5, 28, 38},
    {6, 30, 34},
    {6, 31, 60},
    {7, 34, 29},
    {7, 36, 34},
    {7, 37, 33},
    {8, 18, 70},
    {8, 36, 44},
    {8, 39, 14},
    {9, 19, 50},
    {9, 41, 16},
    {10, 45, 67},
    {10, 48, 96},
    {12, 38, 60},
    {12, 50, 26},
    {13, 51, 11},
    {13, 52, 101},
    {14, 53, 77},
    {14, 54, 61},
    {15, 25, 49},
    {16, 17, 9},
    {17, 18, 16},
    {18, 29, 113},
    {20, 21, 41},
    {22, 23, 20},
    {23, 24, 20},
    {25, 47, 105},
    {25, 49, 80},
    {26, 52, 173},
    {29, 30, 92},
    {31, 32, 57},
    {31, 33, 63},
    {32, 33, 32},
    {34, 35, 25},
    {34, 38, 28},
    {38, 39, 21},
    {39, 40, 30},
    {41, 42, 16},
    {42, 43, 20},
    {42, 44, 53},
    {45, 46, 46},
    {46, 47, 44},
    {47, 49, 54},
    {47, 54, 100},
};

inline Grafo construir_grafo_municipios() {
    std::vector<std::string> nombres;
    for (const auto& m : MUNICIPIOS) nombres.push_back(m.capital);
    Grafo g(static_cast<int>(MUNICIPIOS.size()), false, nombres);
    for (const auto& a : ARISTAS_MUNICIPIOS) g.agregar_arista(a.u, a.v, a.km);
    return g;
}

}  // namespace grafos::datos
