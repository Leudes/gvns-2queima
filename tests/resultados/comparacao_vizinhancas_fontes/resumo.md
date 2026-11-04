# Comparação das vizinhanças ampliadas

Compara o GVNS de fontes original com a variante que acrescenta reversão, realocação de bloco e troca de blocos, em 10 grafos e 10 sementes.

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
| GVNS_fontes_ampliado | ciclo_n100.txt | 10 | 51.000000 | 51 | 0.000000 | 179.350300 |
| GVNS_fontes_ampliado | cubic_100.txt | 10 | 28.000000 | 28 | 0.000000 | 457.323700 |
| GVNS_fontes_ampliado | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 51.812200 |
| GVNS_fontes_ampliado | cycle10-order250.txt | 10 | 126.000000 | 126 | 0.000000 | 380.001900 |
| GVNS_fontes_ampliado | dwt__162.txt | 10 | 10.800000 | 10 | 0.400000 | 696.983500 |
| GVNS_fontes_ampliado | grade_10x10.txt | 10 | 14.800000 | 14 | 0.400000 | 420.117400 |
| GVNS_fontes_ampliado | nos7.txt | 10 | 22.100000 | 21 | 0.538516 | 8408.449200 |
| GVNS_fontes_ampliado | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 133.627500 |
| GVNS_fontes_ampliado | random_esparso_n200_d3.txt | 10 | 12.800000 | 12 | 0.400000 | 1643.946400 |
| GVNS_fontes_ampliado | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 219.605600 |

## Comparação pareada com a versão-base

| Grafo | Vitórias | Empates | Derrotas |
|---|---:|---:|---:|
| ciclo_n100.txt | 0 | 10 | 0 |
| cubic_100.txt | 1 | 9 | 0 |
| cycle1-order25.txt | 0 | 10 | 0 |
| cycle10-order250.txt | 0 | 10 | 0 |
| dwt__162.txt | 2 | 8 | 0 |
| grade_10x10.txt | 2 | 8 | 0 |
| nos7.txt | 2 | 5 | 3 |
| random_denso_n50_p30.txt | 0 | 10 | 0 |
| random_esparso_n200_d3.txt | 0 | 6 | 4 |
| steam3.txt | 0 | 10 | 0 |
| TOTAL | 7 | 86 | 7 |

## Contribuição das vizinhanças

| Vizinhança | Chamadas | Avaliações | Melhorias | Melhorias/1000 avaliações | Tempo (ms) |
|---|---:|---:|---:|---:|---:|
| remocao | 206500 | 3285123 | 28305 | 8.616116 | 14651.200000 |
| substituicao | 177081 | 14205577 | 47437 | 3.339322 | 56161.031000 |
| realocacao | 125090 | 4582436 | 90313 | 19.708513 | 25248.584000 |
| troca | 32774 | 1550766 | 9202 | 5.933842 | 8755.687000 |
| reversao | 22833 | 942227 | 2655 | 2.817792 | 6135.553000 |
| realocacao_bloco | 19632 | 1131268 | 411 | 0.363309 | 6343.044000 |
| troca_blocos | 18517 | 656333 | 172 | 0.262062 | 4707.001000 |
| adicao | 17949 | 828069 | 11509 | 13.898600 | 3008.803000 |

## Configuração

| Parâmetro | Valor |
|---|---:|
| repeticoes | 10 |
| semente_inicial | 0 |
| novas_vizinhancas | reversao,realocacao_bloco,troca_blocos |
