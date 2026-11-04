# Comparação rápida do GVNS com o BRKGA

Compara o GVNS inicial com resultados já disponíveis do BRKGA em 10 grafos, usando 10 sementes e limite de 0,04 segundo por execução do GVNS.

| Grafo | GVNS médio | GVNS melhor | GVNS tempo (ms) | V4 médio | V4 melhor | Melhor BRKGA médio | Melhor BRKGA | V5 médio | V5 melhor |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ciclo_n100.txt | 51.000 | 51 | 40.056 | 51.000 | 51 | 51.000 | 51 | 51.967 | 51 |
| cubic_100.txt | 28.700 | 28 | 40.201 | 29.400 | 29 | 29.000 | 29 | 28.733 | 28 |
| cycle1-order25.txt | 14.000 | 14 | 40.001 | 14.000 | 14 | 14.000 | 14 | 14.000 | 14 |
| cycle10-order250.txt | 126.000 | 126 | 40.002 | 126.000 | 126 | 126.000 | 126 | 129.967 | 128 |
| dwt__162.txt | 11.000 | 11 | 40.002 | 11.900 | 11 | 11.900 | 11 | 11.400 | 11 |
| grade_10x10.txt | 15.100 | 15 | 40.001 | 16.200 | 15 | 16.200 | 15 | 15.767 | 15 |
| nos7.txt | 27.400 | 25 | 40.067 | 25.900 | 25 | 25.900 | 24 | 24.167 | 23 |
| random_denso_n50_p30.txt | 4.000 | 4 | 40.002 | 4.000 | 4 | 4.000 | 4 | 4.000 | 4 |
| random_esparso_n200_d3.txt | 12.900 | 12 | 40.004 | 14.000 | 13 | 14.000 | 13 | 13.467 | 13 |
| steam3.txt | 7.400 | 7 | 40.002 | 7.400 | 7 | 7.400 | 7 | 7.267 | 7 |
| aggregate | 29.750 |  | 40.034 | 29.980 |  | 29.940 |  | 30.073 |  |

## Configuração

| Parâmetro | Valor |
|---|---:|
| instances | 10 |
| trials_per_instance | 10 |
| seeds | 0-9 |
| gvns_time_limit_seconds | 0.04 |
| gvns_kmax | 5 |
| gvns_no_improvement_limit | 100 |
| gvns_evaluations_per_neighborhood | 100 |
| gvns_vnd_evaluations | 2000 |
| gvns_vs_v4_better_equal_worse | 36/56/8 |
| gvns_vs_best_of_four_brkga_better_equal_worse | 30/59/11 |
| independently_validated_gvns_sequences | 100/100 |
