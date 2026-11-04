# Comparação do GVNS com os BRKGAs calibrados

Compara o GVNS de fontes e o GVNS de permutação com as seis versões do BRKGA em 10 grafos e 10 sementes, antes da calibração dos parâmetros do GVNS.

## Resumo geral

| Versão | Execuções | Fitness médio | Gap médio (%) | Tempo médio (ms) | Vitórias ou empates |
|---|---:|---:|---:|---:|---:|
| GVNS_fontes | 100 | 29.070000 | 2.654762 | 1203.271310 | 6 |
| GVNS_permutacao | 100 | 29.350000 | 4.669048 | 853.137760 | 6 |
| V1_cromossomo | 100 | 29.870000 | 3.605789 | 2835.469780 | 5 |
| V2_grau_estatico | 100 | 30.030000 | 4.249533 | 2585.630080 | 3 |
| V3_reparo_grau_relativo | 100 | 29.650000 | 4.133520 | 934.918670 | 4 |
| V4_reparo_gatilho | 100 | 29.240000 | 3.110878 | 2174.054330 | 4 |
| V5_reparo_combinado | 100 | 29.120000 | 2.680719 | 3924.440390 | 5 |
| V6_permutacao_pura | 100 | 29.860000 | 3.654762 | 2944.492640 | 3 |

## Resultado por grafo

| Versão | Grafo | Execuções | Fitness médio | Melhor fitness | Desvio | Tempo médio (ms) |
|---|---:|---:|---:|---:|---:|---:|
| GVNS_fontes | ciclo_n100.txt | 10 | 51.000000 | 51 | 0.000000 | 138.308900 |
| GVNS_fontes | cubic_100.txt | 10 | 28.100000 | 28 | 0.300000 | 416.265200 |
| GVNS_fontes | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 46.170200 |
| GVNS_fontes | cycle10-order250.txt | 10 | 126.000000 | 126 | 0.000000 | 236.396200 |
| GVNS_fontes | dwt__162.txt | 10 | 11.000000 | 11 | 0.000000 | 777.771100 |
| GVNS_fontes | grade_10x10.txt | 10 | 15.000000 | 15 | 0.000000 | 369.932800 |
| GVNS_fontes | nos7.txt | 10 | 22.200000 | 21 | 0.871780 | 8154.608700 |
| GVNS_fontes | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 135.844200 |
| GVNS_fontes | random_esparso_n200_d3.txt | 10 | 12.400000 | 12 | 0.489898 | 1558.284300 |
| GVNS_fontes | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 199.131500 |
| GVNS_permutacao | ciclo_n100.txt | 10 | 51.000000 | 51 | 0.000000 | 137.351200 |
| GVNS_permutacao | cubic_100.txt | 10 | 28.000000 | 28 | 0.000000 | 491.398300 |
| GVNS_permutacao | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 51.361400 |
| GVNS_permutacao | cycle10-order250.txt | 10 | 126.000000 | 126 | 0.000000 | 230.040600 |
| GVNS_permutacao | dwt__162.txt | 10 | 11.300000 | 11 | 0.458258 | 614.349900 |
| GVNS_permutacao | grade_10x10.txt | 10 | 15.200000 | 15 | 0.400000 | 222.371900 |
| GVNS_permutacao | nos7.txt | 10 | 23.300000 | 22 | 0.781025 | 5979.145100 |
| GVNS_permutacao | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 101.144200 |
| GVNS_permutacao | random_esparso_n200_d3.txt | 10 | 13.700000 | 13 | 0.458258 | 569.015000 |
| GVNS_permutacao | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 135.200000 |
| V1_cromossomo | ciclo_n100.txt | 10 | 52.600000 | 52 | 0.489898 | 1548.261000 |
| V1_cromossomo | cubic_100.txt | 10 | 28.700000 | 28 | 0.458258 | 1541.135000 |
| V1_cromossomo | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 332.537200 |
| V1_cromossomo | cycle10-order250.txt | 10 | 131.900000 | 129 | 1.813836 | 4335.851000 |
| V1_cromossomo | dwt__162.txt | 10 | 10.800000 | 10 | 0.400000 | 2300.832000 |
| V1_cromossomo | grade_10x10.txt | 10 | 15.000000 | 15 | 0.000000 | 1398.915000 |
| V1_cromossomo | nos7.txt | 10 | 22.000000 | 21 | 0.447214 | 11942.790000 |
| V1_cromossomo | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 899.337600 |
| V1_cromossomo | random_esparso_n200_d3.txt | 10 | 12.700000 | 12 | 0.458258 | 3015.090000 |
| V1_cromossomo | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 1039.949000 |
| V2_grau_estatico | ciclo_n100.txt | 10 | 52.900000 | 52 | 0.300000 | 1240.519000 |
| V2_grau_estatico | cubic_100.txt | 10 | 28.800000 | 28 | 0.400000 | 1563.990000 |
| V2_grau_estatico | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 262.691100 |
| V2_grau_estatico | cycle10-order250.txt | 10 | 132.400000 | 130 | 1.200000 | 3603.752000 |
| V2_grau_estatico | dwt__162.txt | 10 | 11.000000 | 11 | 0.000000 | 2164.972000 |
| V2_grau_estatico | grade_10x10.txt | 10 | 15.000000 | 15 | 0.000000 | 1297.558000 |
| V2_grau_estatico | nos7.txt | 10 | 22.300000 | 22 | 0.458258 | 11424.210000 |
| V2_grau_estatico | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 765.892700 |
| V2_grau_estatico | random_esparso_n200_d3.txt | 10 | 12.900000 | 12 | 0.300000 | 2644.002000 |
| V2_grau_estatico | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 888.714000 |
| V3_reparo_grau_relativo | ciclo_n100.txt | 10 | 51.600000 | 51 | 0.489898 | 434.167900 |
| V3_reparo_grau_relativo | cubic_100.txt | 10 | 30.100000 | 28 | 1.135782 | 410.484700 |
| V3_reparo_grau_relativo | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 64.972700 |
| V3_reparo_grau_relativo | cycle10-order250.txt | 10 | 128.600000 | 128 | 0.489898 | 1855.225000 |
| V3_reparo_grau_relativo | dwt__162.txt | 10 | 11.000000 | 11 | 0.000000 | 563.611500 |
| V3_reparo_grau_relativo | grade_10x10.txt | 10 | 14.900000 | 14 | 0.300000 | 477.124700 |
| V3_reparo_grau_relativo | nos7.txt | 10 | 22.400000 | 22 | 0.489898 | 4341.665000 |
| V3_reparo_grau_relativo | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 192.027500 |
| V3_reparo_grau_relativo | random_esparso_n200_d3.txt | 10 | 12.900000 | 12 | 0.300000 | 759.071800 |
| V3_reparo_grau_relativo | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 250.835900 |
| V4_reparo_gatilho | ciclo_n100.txt | 10 | 51.100000 | 51 | 0.300000 | 1233.038000 |
| V4_reparo_gatilho | cubic_100.txt | 10 | 28.500000 | 28 | 0.500000 | 1285.819000 |
| V4_reparo_gatilho | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 263.626300 |
| V4_reparo_gatilho | cycle10-order250.txt | 10 | 127.000000 | 126 | 0.447214 | 3883.053000 |
| V4_reparo_gatilho | dwt__162.txt | 10 | 11.000000 | 11 | 0.000000 | 1548.510000 |
| V4_reparo_gatilho | grade_10x10.txt | 10 | 14.900000 | 14 | 0.300000 | 956.932600 |
| V4_reparo_gatilho | nos7.txt | 10 | 22.100000 | 22 | 0.300000 | 9188.581000 |
| V4_reparo_gatilho | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 586.952300 |
| V4_reparo_gatilho | random_esparso_n200_d3.txt | 10 | 12.800000 | 12 | 0.400000 | 2066.213000 |
| V4_reparo_gatilho | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 727.818100 |
| V5_reparo_combinado | ciclo_n100.txt | 10 | 51.100000 | 51 | 0.300000 | 2583.879000 |
| V5_reparo_combinado | cubic_100.txt | 10 | 28.000000 | 28 | 0.000000 | 5067.185000 |
| V5_reparo_combinado | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 477.719700 |
| V5_reparo_combinado | cycle10-order250.txt | 10 | 126.500000 | 126 | 0.500000 | 7770.469000 |
| V5_reparo_combinado | dwt__162.txt | 10 | 10.800000 | 10 | 0.400000 | 2519.353000 |
| V5_reparo_combinado | grade_10x10.txt | 10 | 15.000000 | 15 | 0.000000 | 1641.488000 |
| V5_reparo_combinado | nos7.txt | 10 | 22.100000 | 22 | 0.300000 | 13646.180000 |
| V5_reparo_combinado | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 849.849200 |
| V5_reparo_combinado | random_esparso_n200_d3.txt | 10 | 12.700000 | 12 | 0.458258 | 3617.643000 |
| V5_reparo_combinado | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 1070.638000 |
| V6_permutacao_pura | ciclo_n100.txt | 10 | 52.700000 | 51 | 0.640312 | 1481.005000 |
| V6_permutacao_pura | cubic_100.txt | 10 | 28.600000 | 28 | 0.489898 | 1711.386000 |
| V6_permutacao_pura | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 279.455500 |
| V6_permutacao_pura | cycle10-order250.txt | 10 | 131.700000 | 130 | 0.900000 | 4604.683000 |
| V6_permutacao_pura | dwt__162.txt | 10 | 11.000000 | 11 | 0.000000 | 2256.561000 |
| V6_permutacao_pura | grade_10x10.txt | 10 | 15.000000 | 15 | 0.000000 | 1409.365000 |
| V6_permutacao_pura | nos7.txt | 10 | 22.100000 | 22 | 0.300000 | 12534.530000 |
| V6_permutacao_pura | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 758.037800 |
| V6_permutacao_pura | random_esparso_n200_d3.txt | 10 | 12.500000 | 12 | 0.500000 | 3515.398000 |
| V6_permutacao_pura | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 894.505100 |

## Comparação pareada

| GVNS | BRKGA | Vitórias | Empates | Derrotas |
|---|---:|---:|---:|---:|
| GVNS_fontes | V1_cromossomo | 32 | 61 | 7 |
| GVNS_fontes | V2_grau_estatico | 38 | 58 | 4 |
| GVNS_fontes | V3_reparo_grau_relativo | 35 | 61 | 4 |
| GVNS_fontes | V4_reparo_gatilho | 22 | 73 | 5 |
| GVNS_fontes | V5_reparo_combinado | 12 | 81 | 7 |
| GVNS_fontes | V6_permutacao_pura | 31 | 63 | 6 |
| GVNS_permutacao | V1_cromossomo | 27 | 51 | 22 |
| GVNS_permutacao | V2_grau_estatico | 29 | 51 | 20 |
| GVNS_permutacao | V3_reparo_grau_relativo | 25 | 56 | 19 |
| GVNS_permutacao | V4_reparo_gatilho | 15 | 63 | 22 |
| GVNS_permutacao | V5_reparo_combinado | 6 | 72 | 22 |
| GVNS_permutacao | V6_permutacao_pura | 25 | 54 | 21 |

## Configuração

| Parâmetro | Valor |
|---|---:|
| repeticoes | 10 |
| semente_inicial | 0 |
| referencia_tempo | V5_reparo_combinado |
