#include "asignacion.h"

#include "conectividad.h"
#include "dijkstra.h"
#include "mochila.h"

#include <string.h>

static void ordenar_por_prioridad(int *idx, int n, const ListaPedidos *lista) {
    int i, j;                                                          // O(1)
    for (i = 1; i < n; i++) {                                          // Se ejecuta n - 1 veces
        int actual = idx[i];                                           // O(1)
        j = i;                                                         // O(1)
        while (j > 0 && lista->pedidos[actual].prioridad > lista->pedidos[idx[j - 1]].prioridad) { // Hasta i veces en el peor caso
            idx[j] = idx[j - 1];                                       // O(1)
            j--;                                                       // O(1)
        }
        idx[j] = actual;                                               // O(1)
    }
}

// COMPLEJIDAD TOTAL (ordenar_por_prioridad): O(n^2)

static int courier_con_menos_carga(const ResultadoAsignacion *asig, int n_rep) {
    int mejor = 0;                                                     // O(1)
    int i;                                                             // O(1)
    for (i = 1; i < n_rep; i++) {                                      // Se ejecuta R - 1 veces (R = n_rep)
        if (asig->cargas[i].n_candidatos < asig->cargas[mejor].n_candidatos) { // O(1)
            mejor = i;                                                 // O(1)
        }
    }
    return mejor;                                                      // O(1)
}

// COMPLEJIDAD TOTAL (courier_con_menos_carga): O(R) donde R es el numero de repartidores

static void aplicar_mochila_a_carga(const ListaPedidos *lista, CargaRepartidor *carga, int cap_entera,
                                    int *quedan, int *n_quedan) {
    int peso[PEDIDOS_MAX];                                             // O(1) espacio estatico
    int valor[PEDIDOS_MAX];                                            // O(1) espacio estatico
    ResultadoMochila m;                                                // O(1)
    int i;                                                             // O(1)
    if (carga->n_candidatos == 0) {                                    // O(1)
        carga->n_elegidos = 0;                                         // O(1)
        carga->valor_mochila = 0;                                      // O(1)
        carga->peso_kg = 0.0;                                          // O(1)
        return;                                                        // O(1)
    }
    for (i = 0; i < carga->n_candidatos; i++) {                        // O(k) donde k = n_candidatos del repartidor
        int pi = carga->indices_candidato[i];                          // O(1)
        peso[i] = peso_a_entero(lista->pedidos[pi].peso_paquete);      // O(1)
        valor[i] = lista->pedidos[pi].prioridad;                       // O(1)
    }
    mochila_cero_uno(peso, valor, carga->n_candidatos, cap_entera, &m); // O(k * W)
    carga->n_elegidos = 0;                                             // O(1)
    carga->valor_mochila = m.valor_total;                              // O(1)
    carga->peso_kg = m.peso_kg;                                        // O(1)
    for (i = 0; i < carga->n_candidatos; i++) {                        // O(k)
        if (m.elegido[i]) {                                            // O(1)
            carga->indices_elegido[carga->n_elegidos++] = carga->indices_candidato[i]; // O(1)
        } else {
            quedan[(*n_quedan)++] = carga->indices_candidato[i];       // O(1)
        }
    }
}

// COMPLEJIDAD TOTAL (aplicar_mochila_a_carga): O(k * W) donde k es la cantidad de candidatos del repartidor y W la capacidad discretizada

static int peso_carga(const ListaPedidos *lista, const CargaRepartidor *carga) {
    int s = 0;                                                         // O(1)
    int i;                                                             // O(1)
    for (i = 0; i < carga->n_elegidos; i++) {                          // Se ejecuta e veces (e = n_elegidos <= n)
        s += peso_a_entero(lista->pedidos[carga->indices_elegido[i]].peso_paquete); // O(1)
    }
    return s;                                                          // O(1)
}

// COMPLEJIDAD TOTAL (peso_carga): O(e) donde e es el numero de pedidos elegidos (peor caso O(n))

static int intentar_colocar(const ListaPedidos *lista, ResultadoAsignacion *asig, int pi, int cap_entera) {
    int r;                                                             // O(1)
    int mejor = -1;                                                    // O(1)
    int mejor_resto = -1;                                              // O(1)
    int p = peso_a_entero(lista->pedidos[pi].peso_paquete);            // O(1)
    for (r = 0; r < asig->n_repartidores; r++) {                       // Se ejecuta R veces (R = n_repartidores)
        int usado = peso_carga(lista, &asig->cargas[r]);               // O(e) donde e <= n
        int resto = cap_entera - usado;                                // O(1)
        if (p <= resto && resto > mejor_resto) {                       // O(1)
            mejor_resto = resto;                                       // O(1)
            mejor = r;                                                 // O(1)
        }
    }
    if (mejor < 0) {                                                   // O(1)
        return 0;                                                      // O(1)
    }
    {
        CargaRepartidor *c = &asig->cargas[mejor];                     // O(1)
        c->indices_elegido[c->n_elegidos++] = pi;                      // O(1)
        c->valor_mochila += lista->pedidos[pi].prioridad;              // O(1)
        c->peso_kg += lista->pedidos[pi].peso_paquete;                 // O(1)
    }
    return 1;                                                          // O(1)
}

// COMPLEJIDAD TOTAL (intentar_colocar): O(R * n) donde R es el numero de repartidores y n el total de pedidos

int planificar_repartos(const Grafo *grafo, const ListaPedidos *lista, int n_repartidores, double capacidad_kg,
                        ResultadoAsignacion *salida) {
    int marcado_bfs[GRAFO_MAX_NODOS];                                  // O(1) espacio estatico
    int marcado_dfs[GRAFO_MAX_NODOS];                                  // O(1) espacio estatico
    int candidatos[PEDIDOS_MAX];                                       // O(1) espacio estatico
    int n_cand = 0;                                                    // O(1)
    int quedan[PEDIDOS_MAX];                                           // O(1) espacio estatico
    int n_quedan = 0;                                                  // O(1)
    int indice_almacen;                                                // O(1)
    int cap_entera;                                                    // O(1)
    int i, r;                                                          // O(1)

    memset(salida, 0, sizeof(*salida));                                // O(1)
    if (n_repartidores < 2) {                                          // O(1)
        n_repartidores = 2;                                            // O(1)
    }
    if (n_repartidores > REPARTIDORES_MAX) {                           // O(1)
        n_repartidores = REPARTIDORES_MAX;                             // O(1)
    }
    if (capacidad_kg <= 0.0) {                                         // O(1)
        capacidad_kg = 5.0;                                            // O(1)
    }
    salida->n_repartidores = n_repartidores;                           // O(1)
    salida->capacidad_kg = capacidad_kg;                               // O(1)
    cap_entera = peso_a_entero(capacidad_kg);                          // O(1)
    for (r = 0; r < n_repartidores; r++) {                             // O(R)
        salida->cargas[r].id = r + 1;                                  // O(1)
    }

    indice_almacen = grafo_buscar_indice(grafo, grafo->id_nodo_almacen); // O(V) donde V = n_nodos
    if (indice_almacen < 0) {                                          // O(1)
        return -1;                                                     // O(1)
    }
    bfs_marcar_alcanzables(grafo, indice_almacen, marcado_bfs);        // O(V + E)
    dfs_marcar_alcanzables(grafo, indice_almacen, marcado_dfs);        // O(V + E)
    (void)marcado_dfs;                                                 // O(1)

    for (i = 0; i < lista->n_pedidos; i++) {                           // Se ejecuta p veces (p = n_pedidos)
        int di = grafo_buscar_indice(grafo, lista->pedidos[i].nodo_destino); // O(V) -> O(p * V) en total
        if (di < 0 || !marcado_bfs[di]) {                              // O(1)
            salida->indices_inalcanzable[salida->n_inalcanzables++] = i; // O(1)
        } else {
            candidatos[n_cand++] = i;                                  // O(1)
        }
    }
    ordenar_por_prioridad(candidatos, n_cand, lista);                  // O(p^2)

    for (i = 0; i < n_cand; i++) {                                     // Se ejecuta hasta p veces
        int dest = courier_con_menos_carga(salida, n_repartidores);    // O(R) -> O(p * R) en total
        CargaRepartidor *c = &salida->cargas[dest];                    // O(1)
        c->indices_candidato[c->n_candidatos++] = candidatos[i];       // O(1)
    }

    for (r = 0; r < n_repartidores; r++) {                             // Se ejecuta R veces; la suma de candidatos es p -> O(p * W) en total
        aplicar_mochila_a_carga(lista, &salida->cargas[r], cap_entera, quedan, &n_quedan); // O(k_r * W)
    }

    ordenar_por_prioridad(quedan, n_quedan, lista);                    // O(p^2) en el peor caso
    for (i = 0; i < n_quedan; i++) {                                   // Se ejecuta hasta p veces
        if (!intentar_colocar(lista, salida, quedan[i], cap_entera)) { // O(R * p) -> O(R * p^2) en total
            salida->indices_sin_capacidad[salida->n_sin_capacidad++] = quedan[i]; // O(1)
        }
    }
    return 0;                                                          // O(1)
}

// COMPLEJIDAD TOTAL (planificar_repartos): O(V + E + p * V + p * W + R * p^2)
// donde V = nodos, E = aristas, p = pedidos, R = repartidores y W = capacidad discretizada