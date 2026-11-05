#include "conectividad.h"

static void dfs_rec(const Grafo *grafo, int u, int *marcado) {
    int i;                                                             // O(1)
    marcado[u] = 1;                                                   // O(1)
    for (i = 0; i < grafo->nodos[u].n_ady; i++) {                      // Se ejecuta proporcional al grado del nodo (suma m aristas en total)
        int v = grafo->nodos[u].adyacencia[i].indice_destino;          // O(1)
        if (!marcado[v]) {                                             // O(1)
            dfs_rec(grafo, v, marcado);                                // Se invoca como máximo n veces (una por cada nodo visitado)
        }
    }
}


// COMPLEJIDAD TOTAL (dfs_rec): O(n + m)

void bfs_marcar_alcanzables(const Grafo *grafo, int indice_origen, int *marcado) {
    int cola[GRAFO_MAX_NODOS];                                         // O(1) reserva estática
    int cabeza = 0;                                                    // O(1)
    int cola_n = 0;                                                    // O(1)
    int i;                                                             // O(1)
    for (i = 0; i < grafo->n_nodos; i++) {                             // O(n)
        marcado[i] = 0;                                               // O(1)
    }
    if (indice_origen < 0) {                                           // O(1)
        return;                                                        // O(1)
    }
    marcado[indice_origen] = 1;                                        // O(1)
    cola[cola_n++] = indice_origen;                                    // O(1)
    while (cabeza < cola_n) {                                          // Se ejecuta hasta n veces (desencola cada nodo una sola vez)
        int u = cola[cabeza++];                                        // O(1)
        for (i = 0; i < grafo->nodos[u].n_ady; i++) {                  // Se ejecuta m veces en total (recorre todas las aristas adyacentes)
            int v = grafo->nodos[u].adyacencia[i].indice_destino;      // O(1)
            if (!marcado[v]) {                                         // O(1)
                marcado[v] = 1;                                        // O(1)
                cola[cola_n++] = v;                                    // O(1)
            }
        }
    }
}

// COMPLEJIDAD TOTAL(bfs_marcar_alcanzables): O(n + m)

void dfs_marcar_alcanzables(const Grafo *grafo, int indice_origen, int *marcado) {
    int i;                                                             // O(1)
    for (i = 0; i < grafo->n_nodos; i++) {                             // O(n)
        marcado[i] = 0;                                               // O(1)
    }
    if (indice_origen < 0) {                                           // O(1)
        return;                                                        // O(1)
    }
    dfs_rec(grafo, indice_origen, marcado);                            // O(n + m)
}

//COMPLEJIDADL TOTAL (dfs_marcar_alcanzables): O(n + m)
