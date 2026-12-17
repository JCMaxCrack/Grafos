# Compilación y pruebas. Requiere un compilador con C++17 (g++ o clang++).
#
#   make          compila los tres ejecutables de pruebas y build/programa
#   make test     compila y corre las pruebas de los tres algoritmos
#   make clean    borra build/

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -I.

ALGORITMOS := dijkstra bellman_ford floyd_warshall
BINARIOS   := $(addprefix build/,$(ALGORITMOS))
FUENTES    := $(wildcard grafos/algoritmos/*.cpp)
CABECERAS  := $(wildcard grafos/*.hpp) $(wildcard tests/*.hpp)

.PHONY: all test validar clean
all: $(BINARIOS) build/programa

build/%: grafos/algoritmos/%.cpp $(CABECERAS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

build/programa: grafos/programa.cpp $(FUENTES) $(CABECERAS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	@status=0; for b in $(BINARIOS); do ./$$b || status=1; done; ./build/programa validar || status=1; exit $$status

validar: build/programa
	./build/programa validar

clean:
	rm -rf build

# ----------------------------------------------------------------------
# Versión 2 (grafos2/ y tests2/): mismos algoritmos y mismos grafos, pero con
# otro orden de nodos (alfabético) y otra presentación visual por algoritmo.
#
#   make v2        compila build2/ (tres ejecutables de pruebas y build2/programa)
#   make test2     compila y corre las pruebas de la versión 2
#   make clean2    borra build2/
# ----------------------------------------------------------------------
BINARIOS2  := $(addprefix build2/,$(ALGORITMOS))
FUENTES2   := $(wildcard grafos2/algoritmos/*.cpp)
CABECERAS2 := $(wildcard grafos2/*.hpp) $(wildcard tests2/*.hpp)

.PHONY: v2 test2 validar2 clean2
v2: $(BINARIOS2) build2/programa

build2/%: grafos2/algoritmos/%.cpp $(CABECERAS2)
	@mkdir -p build2
	$(CXX) $(CXXFLAGS) $< -o $@

build2/programa: grafos2/programa.cpp $(FUENTES2) $(CABECERAS2)
	@mkdir -p build2
	$(CXX) $(CXXFLAGS) $< -o $@

test2: v2
	@status=0; for b in $(BINARIOS2); do ./$$b || status=1; done; ./build2/programa validar || status=1; exit $$status

validar2: build2/programa
	./build2/programa validar

clean2:
	rm -rf build2
