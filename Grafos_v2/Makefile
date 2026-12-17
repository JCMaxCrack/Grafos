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
