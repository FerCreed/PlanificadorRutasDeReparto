#include "prim.h"

#include "cola_prioridad.h"
#include "dijkstra.h"

int prim_mst(const Grafo *grafo, int indice_inicio, ResultadoPrim *salida) {
    int i;                                                             // O(1)
    int en_arbol[GRAFO_MAX_NODOS];                                     // O(1) 
    double mejor[GRAFO_MAX_NODOS];                                     // O(1)
    int padre[GRAFO_MAX_NODOS];	                                       // O(1)
    ColaPrioridad cola;                                                // O(1)
    ElementoCola extraido;                                             // O(1)
    int tomados;                                                       // O(1)

    salida->n_aristas = 0;                                             // O(1)
    salida->peso_total = 0.0;                                          // O(1)
    if (indice_inicio < 0 || grafo->n_nodos <= 0) {                    // O(1)
        return -1;                                                     // O(1)
    }
    for (i = 0; i < grafo->n_nodos; i++) {                             // O(n)
        en_arbol[i] = 0;                                               // O(1)
        mejor[i] = DIJKSTRA_INF;                                       // O(1)
        padre[i] = -1;                                                 // O(1)
    }
    mejor[indice_inicio] = 0.0;                                        // O(1)
    cola_iniciar(&cola);                                               // O(1)
    cola_insertar(&cola, indice_inicio, 0.0);                          // O(log n)
    tomados = 0;                                                       // O(1)
    while (!cola_vacia(&cola) && tomados < grafo->n_nodos) {           // Se ejecuta hasta n veces para procesar cada nodo
        const NodoGrafo *nodo;                                         // O(1)
        int u;                                                         // O(1)
        if (cola_extraer_minimo(&cola, &extraido) != 0) {              // O(log n)
            break;                                                     // O(1)
        }
        u = extraido.indice_nodo;                                      // O(1)
        if (en_arbol[u]) {                                             // O(1)
            continue;                                                  // O(1)
        }
        en_arbol[u] = 1;                                               // O(1)
        tomados++;                                                     // O(1)
        if (padre[u] >= 0) {                                           // O(1)
            salida->origen[salida->n_aristas] = padre[u];              // O(1)
            salida->destino[salida->n_aristas] = u;                    // O(1)
            salida->peso[salida->n_aristas] = mejor[u];                // O(1)
            salida->peso_total += mejor[u];                            // O(1)
            salida->n_aristas++;                                       // O(1)
        }
        nodo = &grafo->nodos[u];                                       // O(1)
        for (i = 0; i < nodo->n_ady; i++) {                            // Se ejecuta m veces en total (recorre todas las aristas adyacentes)
            int v = nodo->adyacencia[i].indice_destino;                // O(1)
            double w = nodo->adyacencia[i].peso;                       // O(1)
            if (!en_arbol[v] && w < mejor[v]) {                        // O(1)
                mejor[v] = w;                                          // O(1)
                padre[v] = u;                                          // O(1)
                cola_insertar(&cola, v, w);                            // O(log n)
            }
        }
    }
    cola_liberar(&cola);                                               // O(1)
    return 0;                                                          // O(1)
}


 // COMPLEJIDAD TOTAL: O((n + m) log n)
 
