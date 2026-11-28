#include "asignacion.h"

#include "conectividad.h"
#include "dijkstra.h"
#include "mochila.h"

#include <string.h>

static void ordenar_por_prioridad(int *idx, int n, const ListaPedidos *lista) {
    int i, j;
    for (i = 1; i < n; i++) {
        int actual = idx[i];
        j = i;
        while (j > 0 && lista->pedidos[actual].prioridad > lista->pedidos[idx[j - 1]].prioridad) {
            idx[j] = idx[j - 1];
            j--;
        }
        idx[j] = actual;
    }
}

static int courier_con_menos_carga(const ResultadoAsignacion *asig, int n_rep) {
    int mejor = 0;
    int i;
    for (i = 1; i < n_rep; i++) {
        if (asig->cargas[i].n_candidatos < asig->cargas[mejor].n_candidatos) {
            mejor = i;
        }
    }
    return mejor;
}

static void aplicar_mochila_a_carga(const ListaPedidos *lista, CargaRepartidor *carga, int cap_entera,
                                    int *quedan, int *n_quedan) {
    int peso[PEDIDOS_MAX];
    int valor[PEDIDOS_MAX];
    ResultadoMochila m;
    int i;
    if (carga->n_candidatos == 0) {
        carga->n_elegidos = 0;
        carga->valor_mochila = 0;
        carga->peso_kg = 0.0;
        return;
    }
    for (i = 0; i < carga->n_candidatos; i++) {
        int pi = carga->indices_candidato[i];
        peso[i] = peso_a_entero(lista->pedidos[pi].peso_paquete);
        valor[i] = lista->pedidos[pi].prioridad;
    }
    mochila_cero_uno(peso, valor, carga->n_candidatos, cap_entera, &m);
    carga->n_elegidos = 0;
    carga->valor_mochila = m.valor_total;
    carga->peso_kg = m.peso_kg;
    for (i = 0; i < carga->n_candidatos; i++) {
        if (m.elegido[i]) {
            carga->indices_elegido[carga->n_elegidos++] = carga->indices_candidato[i];
        } else {
            quedan[(*n_quedan)++] = carga->indices_candidato[i];
        }
    }
}

static int peso_carga(const ListaPedidos *lista, const CargaRepartidor *carga) {
    int s = 0;
    int i;
    for (i = 0; i < carga->n_elegidos; i++) {
        s += peso_a_entero(lista->pedidos[carga->indices_elegido[i]].peso_paquete);
    }
    return s;
}

static int intentar_colocar(const ListaPedidos *lista, ResultadoAsignacion *asig, int pi, int cap_entera) {
    int r;
    int mejor = -1;
    int mejor_resto = -1;
    int p = peso_a_entero(lista->pedidos[pi].peso_paquete);
    for (r = 0; r < asig->n_repartidores; r++) {
        int usado = peso_carga(lista, &asig->cargas[r]);
        int resto = cap_entera - usado;
        if (p <= resto && resto > mejor_resto) {
            mejor_resto = resto;
            mejor = r;
        }
    }
    if (mejor < 0) {
        return 0;
    }
    {
        CargaRepartidor *c = &asig->cargas[mejor];
        c->indices_elegido[c->n_elegidos++] = pi;
        c->valor_mochila += lista->pedidos[pi].prioridad;
        c->peso_kg += lista->pedidos[pi].peso_paquete;
    }
    return 1;
}

int planificar_repartos(const Grafo *grafo, const ListaPedidos *lista, int n_repartidores, double capacidad_kg,
                        ResultadoAsignacion *salida) {
    int marcado_bfs[GRAFO_MAX_NODOS];
    int marcado_dfs[GRAFO_MAX_NODOS];
    int candidatos[PEDIDOS_MAX];
    int n_cand = 0;
    int quedan[PEDIDOS_MAX];
    int n_quedan = 0;
    int indice_almacen;
    int cap_entera;
    int i, r;

    memset(salida, 0, sizeof(*salida));
    if (n_repartidores < 2) {
        n_repartidores = 2;
    }
    if (n_repartidores > REPARTIDORES_MAX) {
        n_repartidores = REPARTIDORES_MAX;
    }
    if (capacidad_kg <= 0.0) {
        capacidad_kg = 5.0;
    }
    salida->n_repartidores = n_repartidores;
    salida->capacidad_kg = capacidad_kg;
    cap_entera = peso_a_entero(capacidad_kg);
    for (r = 0; r < n_repartidores; r++) {
        salida->cargas[r].id = r + 1;
    }

    indice_almacen = grafo_buscar_indice(grafo, grafo->id_nodo_almacen);
    if (indice_almacen < 0) {
        return -1;
    }
    bfs_marcar_alcanzables(grafo, indice_almacen, marcado_bfs);
    dfs_marcar_alcanzables(grafo, indice_almacen, marcado_dfs);
    (void)marcado_dfs;

    for (i = 0; i < lista->n_pedidos; i++) {
        int di = grafo_buscar_indice(grafo, lista->pedidos[i].nodo_destino);
        if (di < 0 || !marcado_bfs[di]) {
            salida->indices_inalcanzable[salida->n_inalcanzables++] = i;
        } else {
            candidatos[n_cand++] = i;
        }
    }
    ordenar_por_prioridad(candidatos, n_cand, lista);

    for (i = 0; i < n_cand; i++) {
        int dest = courier_con_menos_carga(salida, n_repartidores);
        CargaRepartidor *c = &salida->cargas[dest];
        c->indices_candidato[c->n_candidatos++] = candidatos[i];
    }

    for (r = 0; r < n_repartidores; r++) {
        aplicar_mochila_a_carga(lista, &salida->cargas[r], cap_entera, quedan, &n_quedan);
    }

    ordenar_por_prioridad(quedan, n_quedan, lista);
    for (i = 0; i < n_quedan; i++) {
        if (!intentar_colocar(lista, salida, quedan[i], cap_entera)) {
            salida->indices_sin_capacidad[salida->n_sin_capacidad++] = quedan[i];
        }
    }
    return 0;
}
