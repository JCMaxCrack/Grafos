"""Excepciones del proyecto.

Definen los casos límite en los que un algoritmo de caminos mínimos no puede
entregar una respuesta válida. Todas heredan de ``ValueError`` para poder
capturarlas de forma genérica en el programa de consola.
"""


class PesoNegativoError(ValueError):
    """Dijkstra recibió un grafo con al menos una arista de peso negativo.

    Dijkstra solo es correcto con pesos no negativos, por eso se rechaza la
    entrada en lugar de devolver un resultado posiblemente erróneo.
    """


class CicloNegativoError(ValueError):
    """La distancia origen -> destino no está definida por un ciclo negativo.

    Ocurre cuando existe un ciclo de peso total negativo que se puede recorrer
    en algún camino del origen al destino: cada vuelta reduce la distancia y no
    existe un mínimo. Lo lanzan Bellman-Ford y Floyd-Warshall.
    """
