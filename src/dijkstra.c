#include "dijkstra.h"

#include "cola_prioridad.h"

void dijkstra_desde(const Grafo *grafo, int indice_origen, ResultadoDijkstra *salida) {
    int i;                                                             // O(1)
    ColaPrioridad cola;                                                // O(1)
    ElementoCola extraido;                                             // O(1)

    for (i = 0; i < grafo->n_nodos; i++) {                             // O(n)
        salida->distancia[i] = DIJKSTRA_INF;                           // O(1)
        salida->anterior[i] = -1;                                      // O(1)
    }
    if (indice_origen < 0 || indice_origen >= grafo->n_nodos) {        // O(1)
        return;                                                        // O(1)
    }
    salida->distancia[indice_origen] = 0.0;                            // O(1)
    cola_iniciar(&cola);                                               // O(1)
    cola_insertar(&cola, indice_origen, 0.0);                          // O(log n)

    while (!cola_vacia(&cola)) {                                       // Se ejecuta hasta n (nodos) veces
        const NodoGrafo *nodo;                                         // O(1)
        if (cola_extraer_minimo(&cola, &extraido) != 0) {              // O(log n)
            break;                                                     // O(1)
        }
        if (extraido.clave > salida->distancia[extraido.indice_nodo]) { // O(1)
            continue;                                                  // O(1)
        }
        nodo = &grafo->nodos[extraido.indice_nodo];                    // O(1)
        for (i = 0; i < nodo->n_ady; i++) {                            // Se ejecuta m (aristas) veces en total
            int v = nodo->adyacencia[i].indice_destino;                // O(1)
            double nd = salida->distancia[extraido.indice_nodo] + nodo->adyacencia[i].peso; // O(1)
            if (nd < salida->distancia[v]) {                           // O(1)
                salida->distancia[v] = nd;                             // O(1)
                salida->anterior[v] = extraido.indice_nodo;            // O(1)
                cola_insertar(&cola, v, nd);                           // O(log n)
            }
        }
    }
    cola_liberar(&cola);                                               // O(1)
}


 // COMPLEJIDAD TOTAL: O((n + m) log n)


int dijkstra_alcanzable(const ResultadoDijkstra *r, int indice_destino) {
    return indice_destino >= 0 && r->distancia[indice_destino] < DIJKSTRA_INF / 2.0; // O(1)
}

// COMPLEJIDAD TOTAL: O(1)

int dijkstra_reconstruir(const ResultadoDijkstra *r, int indice_destino, int *salida_indices, int max_salida) {
    int pila[GRAFO_MAX_NODOS];                                         // O(1) espacio reservado estático (o O(n) respecto a la constante)
    int n_pila = 0;                                                    // O(1)
    int actual = indice_destino;                                       // O(1)
    int i;                                                             // O(1)
    if (!dijkstra_alcanzable(r, indice_destino) || max_salida <= 0) {   // O(1)
        return 0;                                                      // O(1)
    }
    while (actual >= 0 && n_pila < GRAFO_MAX_NODOS) {                  // Se ejecuta k veces (k = numero de nodos en el camino reconstruido, k <= n)
        pila[n_pila++] = actual;                                       // O(1)
        if (r->anterior[actual] == actual) {                           // O(1)
            break;                                                     // O(1)
        }
        actual = r->anterior[actual];                                  // O(1)
    }
    if (n_pila > max_salida) {                                         // O(1)
        n_pila = max_salida;                                           // O(1)
    }
    for (i = 0; i < n_pila; i++) {                                     // Se ejecuta k veces (copia del camino invertido)
        salida_indices[i] = pila[n_pila - 1 - i];                      // O(1)
    }
    return n_pila;                                                     // O(1)
}


 // COMPLEJIDAD TOTAL: O(k) donde k es la cantidad de nodos en la ruta (en el peor caso k = n, resultando en O(n))
 
