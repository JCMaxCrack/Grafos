// Preparación de la consola de Windows (no hace nada en Linux ni macOS).
//
// En Windows, la consola por defecto no muestra bien las tildes ni la ñ de los nombres
// (Ascensión, Ñuflo...), y tampoco interpreta los colores ANSI. Al iniciar el programa se
// cambia la consola a UTF-8, se activan los colores ANSI y, al terminar, se devuelve la
// página de códigos original.
#pragma once

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <cstdlib>

namespace grafos {
namespace detalle_consola {

inline unsigned int pagina_salida_original = 0;
inline unsigned int pagina_entrada_original = 0;

inline void restaurar() {
    if (pagina_salida_original != 0) SetConsoleOutputCP(pagina_salida_original);
    if (pagina_entrada_original != 0) SetConsoleCP(pagina_entrada_original);
}

// Devuelve true si la consola acepta secuencias de color ANSI.
inline bool preparar() {
    pagina_salida_original = GetConsoleOutputCP();
    pagina_entrada_original = GetConsoleCP();
    if (pagina_salida_original != 0) {
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
        std::atexit(restaurar);
    }
    HANDLE salida = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if (salida == INVALID_HANDLE_VALUE || !GetConsoleMode(salida, &modo)) return false;
    return SetConsoleMode(salida, modo | 0x0004) != 0;  // ENABLE_VIRTUAL_TERMINAL_PROCESSING
}

inline const bool ansi_activo = preparar();

}  // namespace detalle_consola

inline bool consola_acepta_ansi() { return detalle_consola::ansi_activo; }

}  // namespace grafos
#else
namespace grafos {
inline bool consola_acepta_ansi() { return true; }
}  // namespace grafos
#endif
