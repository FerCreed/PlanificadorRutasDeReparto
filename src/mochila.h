#ifndef MOCHILA_H
#define MOCHILA_H

#include "order.h"

#define MOCHILA_ESCALA 10
#define MOCHILA_CAP_MAX 500

typedef struct {
    int n_items;
    int elegido[PEDIDOS_MAX];
    int valor_total;
    int peso_entero;
    double peso_kg;
    int capacidad_entera;
    double capacidad_kg;
} ResultadoMochila;

int peso_a_entero(double kg);
int mochila_cero_uno(const int *peso, const int *valor, int n, int capacidad, ResultadoMochila *salida);

#endif
