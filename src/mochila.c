#include "mochila.h"

#include <string.h>

int peso_a_entero(double kg) {
    if (kg <= 0.0) {                                                   // O(1)
        return 1;                                                      // O(1)
    }
    return (int)(kg * (double)MOCHILA_ESCALA + 0.5);                   // O(1)
}

// COMPLEJIDAD TOTAL (peso_a_entero): O(1)

int mochila_cero_uno(const int *peso, const int *valor, int n, int capacidad, ResultadoMochila *salida) {
    static int dp[PEDIDOS_MAX + 1][MOCHILA_CAP_MAX + 1];               // O(1) espacio estático
    int i, w;                                                          // O(1)

    memset(salida, 0, sizeof(*salida));                                // O(1)
    if (n < 0 || n > PEDIDOS_MAX) {                                    // O(1)
        return -1;                                                     // O(1)
    }
    if (capacidad < 0) {                                               // O(1)
        capacidad = 0;                                                 // O(1)
    }
    if (capacidad > MOCHILA_CAP_MAX) {                                 // O(1)
        capacidad = MOCHILA_CAP_MAX;                                   // O(1)
    }
    salida->n_items = n;                                               // O(1)
    salida->capacidad_entera = capacidad;                              // O(1)
    salida->capacidad_kg = (double)capacidad / (double)MOCHILA_ESCALA; // O(1)

    for (w = 0; w <= capacidad; w++) {                                 // O(W) donde W = capacidad
        dp[0][w] = 0;                                                  // O(1)
    }
    for (i = 1; i <= n; i++) {                                         // Se ejecuta n veces (pedidos)
        int p = peso[i - 1];                                           // O(1)
        int v = valor[i - 1];                                          // O(1)
        if (p < 0) {                                                   // O(1)
            p = 0;                                                     // O(1)
        }
        for (w = 0; w <= capacidad; w++) {                             // Se ejecuta W + 1 veces por cada pedido -> O(n * W) en total
            dp[i][w] = dp[i - 1][w];                                   // O(1)
            if (p <= w) {                                              // O(1)
                int tomar = dp[i - 1][w - p] + v;                      // O(1)
                if (tomar > dp[i][w]) {                                // O(1)
                    dp[i][w] = tomar;                                  // O(1)
                }
            }
        }
    }

    w = capacidad;                                                     // O(1)
    for (i = n; i >= 1; i--) {                                         // Se ejecuta n veces (reconstruccion de elegidos)
        if (dp[i][w] != dp[i - 1][w]) {                                // O(1)
            int p = peso[i - 1];                                       // O(1)
            if (p < 0) {                                               // O(1)
                p = 0;                                                 // O(1)
            }
            salida->elegido[i - 1] = 1;                                // O(1)
            w -= p;                                                    // O(1)
            if (w < 0) {                                               // O(1)
                w = 0;                                                 // O(1)
            }
            salida->peso_entero += p;                                  // O(1)
        } else {
            salida->elegido[i - 1] = 0;                                // O(1)
        }
    }
    salida->valor_total = dp[n][capacidad];                            // O(1)
    salida->peso_kg = (double)salida->peso_entero / (double)MOCHILA_ESCALA; // O(1)
    return 0;                                                          // O(1)
}

// COMPLEJIDAD TOTAL (mochila_cero_uno): O(n * W) donde n es el numero de items y W la capacidad discretizada
