# Reporte técnico U5

Mochila 0/1 y asignación a varios repartidores. Instancia: campus UABC Otay, 12 pedidos, 3 repartidores, capacidad **5.0 kg** (misma unidad que `peso_paquete`).

## Mochila 0/1 (módulo independiente)

**Pregunta:** un solo repartidor, capacidad 5 kg, ¿qué subconjunto maximiza la suma de prioridades sin pasarse de peso?

**Algoritmo:** programación dinámica clásica. Peso entero = `round(kg × 10)`, valor = `prioridad`. Tabla `dp[i][w]`: mejor valor con los primeros `i` pedidos y capacidad `w`. Reconstrucción recorriendo la tabla hacia atrás (`dp[i][w] != dp[i-1][w]` ⇒ se tomó el ítem).

**Complejidad:** \(O(nW)\) con \(n \le 12\) y \(W = 50\). Exacto.

**Medición:** `planner.exe mochila data/map.json data/orders.json --capacidad 5`. Se cronometra solo `mochila_cero_uno`.

| n | W | tiempo |
| ---: | ---: | ---: |
| 12 | 50 | ~0.01 ms |

**Resultado:** valor 18, peso 4.70 kg, elegidos **1, 5, 7, 9** (prioridades 5+4+4+5). Rechazados: 2, 3, 4, 6, 8, 10, 11, 12. Etiqueta: **exacto**.

## Asignación a 2–3 repartidores

**Pregunta del enunciado:** 12 pedidos y 3 repartidores; quién lleva qué, qué se queda fuera por capacidad, qué es exacto y qué es heurístico.

**Pasos:**

1. BFS desde el almacén: inalcanzables fuera (en Otay: ninguno).
2. Ordenar alcanzables por prioridad (inserción).
3. **Asignación heurística:** round-robin al repartidor que menos candidatos lleva (balanceo).
4. **Mochila 0/1 exacta** en cada carga. Lo que no cabe se intenta colocar en otro con hueco; si no, `sin_capacidad`.
5. **Secuenciación** de cada gira (backtracking, \(k\le 10\) ⇒ exacto).

**Resultado con 3 × 5 kg:**

| Repartidor | Pedidos | Valor | Peso | Gira | ¿Exacta? |
| ---: | --- | ---: | ---: | ---: | --- |
| 1 | 1, 2, 5 | 12 | 4.7 kg | 770 m | Sí |
| 2 | 7, 3 | 9 | 4.0 kg | 1334 m | Sí |
| 3 | 9, 11, 4 | 11 | 3.1 kg | 379 m | Sí |

Sin capacidad: **8, 10, 6, 12**. Inalcanzables: ninguno.

Etiquetas: asignación **heurística**; cada mochila **exacta**; cada gira **exacta**. El JSON global lleva `"exact": false` porque el plan completo no es un VRP óptimo.
