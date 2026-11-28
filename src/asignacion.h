#ifndef ASIGNACION_H
#define ASIGNACION_H

#include "graph.h"
#include "order.h"

#define REPARTIDORES_MAX 3

typedef struct {
    int id;
    int n_candidatos;
    int indices_candidato[PEDIDOS_MAX];
    int n_elegidos;
    int indices_elegido[PEDIDOS_MAX];
    int valor_mochila;
    double peso_kg;
} CargaRepartidor;

typedef struct {
    int n_repartidores;
    double capacidad_kg;
    CargaRepartidor cargas[REPARTIDORES_MAX];
    int n_sin_capacidad;
    int indices_sin_capacidad[PEDIDOS_MAX];
    int n_inalcanzables;
    int indices_inalcanzable[PEDIDOS_MAX];
} ResultadoAsignacion;

int planificar_repartos(const Grafo *grafo, const ListaPedidos *lista, int n_repartidores, double capacidad_kg,
                        ResultadoAsignacion *salida);

#endif
