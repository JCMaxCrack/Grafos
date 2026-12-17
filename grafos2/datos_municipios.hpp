// Red vial simplificada de 55 municipios del departamento de Santa Cruz.
// Pesos ESTIMADOS: distancia en línea recta entre coordenadas aproximadas x 1.25,
// salvo 4 aristas tomadas del grafo de provincias. No son distancias viales oficiales.
// No incluye Charagua Iyambae (autonomía indígena).

#pragma once

#include <string>
#include <vector>

#include "grafos2/grafo.hpp"
#include "grafos2/datos_santa_cruz.hpp"

namespace grafos::datos {

// (índice, municipio, provincia)
inline const std::vector<Nodo> MUNICIPIOS = {
    {0, "Ascensión de Guarayos", "Guarayos"},
    {1, "Boyuibe", "Cordillera"},
    {2, "Buena Vista", "Ichilo"},
    {3, "Cabezas", "Cordillera"},
    {4, "Camiri", "Cordillera"},
    {5, "Colpa Bélgica", "Sara"},
    {6, "Comarapa", "Caballero"},
    {7, "Concepción", "Ñuflo de Chávez"},
    {8, "Cotoca", "Andrés Ibáñez"},
    {9, "Cuatro Cañadas", "Ñuflo de Chávez"},
    {10, "Cuevo", "Cordillera"},
    {11, "El Carmen Rivero Tórrez", "Germán Busch"},
    {12, "El Puente", "Guarayos"},
    {13, "El Torno", "Andrés Ibáñez"},
    {14, "El Trigal", "Vallegrande"},
    {15, "Fernández Alonso", "Obispo Santistevan"},
    {16, "General Saavedra", "Obispo Santistevan"},
    {17, "Gutiérrez", "Cordillera"},
    {18, "La Guardia", "Andrés Ibáñez"},
    {19, "Lagunillas", "Cordillera"},
    {20, "Mairana", "Florida"},
    {21, "Mineros", "Obispo Santistevan"},
    {22, "Montero", "Obispo Santistevan"},
    {23, "Moro Moro", "Vallegrande"},
    {24, "Okinawa Uno", "Warnes"},
    {25, "Pailón", "Chiquitos"},
    {26, "Pampa Grande", "Florida"},
    {27, "Porongo", "Andrés Ibáñez"},
    {28, "Portachuelo", "Sara"},
    {29, "Postrer Valle", "Vallegrande"},
    {30, "Pucará", "Vallegrande"},
    {31, "Puerto Quijarro", "Germán Busch"},
    {32, "Puerto Suárez", "Germán Busch"},
    {33, "Quirusillas", "Florida"},
    {34, "Roboré", "Chiquitos"},
    {35, "Saipina", "Caballero"},
    {36, "Samaipata", "Florida"},
    {37, "San Antonio de Lomerío", "Ñuflo de Chávez"},
    {38, "San Carlos", "Ichilo"},
    {39, "San Ignacio de Velasco", "Velasco"},
    {40, "San Javier", "Ñuflo de Chávez"},
    {41, "San José de Chiquitos", "Chiquitos"},
    {42, "San Juan de Yapacaní", "Ichilo"},
    {43, "San Julián", "Ñuflo de Chávez"},
    {44, "San Matías", "Ángel Sandoval"},
    {45, "San Miguel de Velasco", "Velasco"},
    {46, "San Pedro", "Obispo Santistevan"},
    {47, "San Rafael de Velasco", "Velasco"},
    {48, "San Ramón", "Ñuflo de Chávez"},
    {49, "Santa Cruz de la Sierra", "Andrés Ibáñez"},
    {50, "Santa Rosa del Sara", "Sara"},
    {51, "Urubichá", "Guarayos"},
    {52, "Vallegrande", "Vallegrande"},
    {53, "Warnes", "Warnes"},
    {54, "Yapacaní", "Ichilo"},
};

// (nodo u, nodo v, kilómetros)
inline const std::vector<AristaDato> ARISTAS_MUNICIPIOS = {
    {0, 12, 61},
    {0, 51, 77},
    {1, 4, 63},
    {1, 10, 32},
    {2, 28, 31},
    {2, 38, 11},
    {3, 13, 113},
    {3, 17, 92},
    {4, 10, 57},
    {4, 19, 60},
    {5, 28, 38},
    {5, 53, 10},
    {6, 26, 60},
    {6, 35, 26},
    {7, 37, 96},
    {7, 39, 146},
    {7, 40, 67},
    {8, 25, 49},
    {8, 49, 18},
    {9, 25, 80},
    {9, 43, 54},
    {11, 32, 101},
    {11, 34, 173},
    {12, 43, 100},
    {13, 18, 16},
    {13, 36, 70},
    {14, 23, 25},
    {14, 26, 28},
    {14, 52, 29},
    {15, 21, 20},
    {16, 21, 16},
    {16, 22, 16},
    {17, 19, 34},
    {18, 27, 9},
    {18, 49, 24},
    {20, 26, 21},
    {20, 33, 30},
    {20, 36, 14},
    {21, 46, 53},
    {22, 24, 50},
    {22, 28, 19},
    {22, 53, 22},
    {24, 53, 55},
    {25, 41, 263},
    {25, 43, 105},
    {27, 49, 21},
    {28, 50, 43},
    {29, 36, 44},
    {29, 52, 34},
    {30, 52, 33},
    {31, 32, 11},
    {34, 41, 146},
    {38, 54, 20},
    {39, 44, 341},
    {39, 45, 45},
    {39, 47, 69},
    {40, 48, 46},
    {41, 47, 147},
    {42, 54, 20},
    {43, 48, 44},
    {45, 47, 41},
    {49, 53, 30},
};

inline Grafo construir_grafo_municipios() {
    std::vector<std::string> nombres;
    for (const auto& m : MUNICIPIOS) nombres.push_back(m.capital);
    Grafo g(static_cast<int>(MUNICIPIOS.size()), false, nombres);
    for (const auto& a : ARISTAS_MUNICIPIOS) g.agregar_arista(a.u, a.v, a.km);
    return g;
}

}  // namespace grafos::datos
