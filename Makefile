# Compilación y pruebas. Requiere un compilador con C++17 (g++ o clang++).
#
#   make          compila los tres ejecutables en build/
#   make test     compila y corre las pruebas de los tres algoritmos
#   make clean    borra build/

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic -I.

ALGORITMOS := dijkstra bellman_ford floyd_warshall
BINARIOS   := $(addprefix build/,$(ALGORITMOS))
CABECERAS  := $(wildcard grafos/*.hpp) $(wildcard tests/*.hpp)

.PHONY: all test clean
all: $(BINARIOS)

build/%: grafos/algoritmos/%.cpp $(CABECERAS)
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< -o $@

test: all
	@status=0; for b in $(BINARIOS); do ./$$b || status=1; done; exit $$status

clean:
	rm -rf build
