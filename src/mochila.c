#include "mochila.h"

#include <string.h>

int peso_a_entero(double kg) {
    if (kg <= 0.0) {
        return 1;
    }
    return (int)(kg * (double)MOCHILA_ESCALA + 0.5);
}

int mochila_cero_uno(const int *peso, const int *valor, int n, int capacidad, ResultadoMochila *salida) {
    static int dp[PEDIDOS_MAX + 1][MOCHILA_CAP_MAX + 1];
    int i, w;

    memset(salida, 0, sizeof(*salida));
    if (n < 0 || n > PEDIDOS_MAX) {
        return -1;
    }
    if (capacidad < 0) {
        capacidad = 0;
    }
    if (capacidad > MOCHILA_CAP_MAX) {
        capacidad = MOCHILA_CAP_MAX;
    }
    salida->n_items = n;
    salida->capacidad_entera = capacidad;
    salida->capacidad_kg = (double)capacidad / (double)MOCHILA_ESCALA;

    for (w = 0; w <= capacidad; w++) {
        dp[0][w] = 0;
    }
    for (i = 1; i <= n; i++) {
        int p = peso[i - 1];
        int v = valor[i - 1];
        if (p < 0) {
            p = 0;
        }
        for (w = 0; w <= capacidad; w++) {
            dp[i][w] = dp[i - 1][w];
            if (p <= w) {
                int tomar = dp[i - 1][w - p] + v;
                if (tomar > dp[i][w]) {
                    dp[i][w] = tomar;
                }
            }
        }
    }

    w = capacidad;
    for (i = n; i >= 1; i--) {
        if (dp[i][w] != dp[i - 1][w]) {
            int p = peso[i - 1];
            if (p < 0) {
                p = 0;
            }
            salida->elegido[i - 1] = 1;
            w -= p;
            if (w < 0) {
                w = 0;
            }
            salida->peso_entero += p;
        } else {
            salida->elegido[i - 1] = 0;
        }
    }
    salida->valor_total = dp[n][capacidad];
    salida->peso_kg = (double)salida->peso_entero / (double)MOCHILA_ESCALA;
    return 0;
}
