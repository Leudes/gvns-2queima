# Comparação da vizinhança de reversão

Compara o GVNS de fontes original com a variante que acrescenta somente reversão, em 10 grafos e 10 sementes.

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
| GVNS_fontes_reversao | ciclo_n100.txt | 10 | 51.000000 | 51 | 0.000000 | 168.553700 |
| GVNS_fontes_reversao | cubic_100.txt | 10 | 28.000000 | 28 | 0.000000 | 469.559800 |
| GVNS_fontes_reversao | cycle1-order25.txt | 10 | 14.000000 | 14 | 0.000000 | 46.417000 |
| GVNS_fontes_reversao | cycle10-order250.txt | 10 | 126.000000 | 126 | 0.000000 | 351.292200 |
| GVNS_fontes_reversao | dwt__162.txt | 10 | 10.900000 | 10 | 0.300000 | 812.192400 |
| GVNS_fontes_reversao | grade_10x10.txt | 10 | 14.800000 | 14 | 0.400000 | 357.953000 |
| GVNS_fontes_reversao | nos7.txt | 10 | 22.000000 | 22 | 0.000000 | 7147.109300 |
| GVNS_fontes_reversao | random_denso_n50_p30.txt | 10 | 4.000000 | 4 | 0.000000 | 136.587200 |
| GVNS_fontes_reversao | random_esparso_n200_d3.txt | 10 | 12.500000 | 12 | 0.500000 | 1840.975900 |
| GVNS_fontes_reversao | steam3.txt | 10 | 7.000000 | 7 | 0.000000 | 214.798600 |

## Comparação pareada com a versão-base

| Grafo | Vitórias | Empates | Derrotas |
|---|---:|---:|---:|
| ciclo_n100.txt | 0 | 10 | 0 |
| cubic_100.txt | 1 | 9 | 0 |
| cycle1-order25.txt | 0 | 10 | 0 |
| cycle10-order250.txt | 0 | 10 | 0 |
| dwt__162.txt | 1 | 9 | 0 |
| grade_10x10.txt | 2 | 8 | 0 |
| nos7.txt | 3 | 5 | 2 |
| random_denso_n50_p30.txt | 0 | 10 | 0 |
| random_esparso_n200_d3.txt | 1 | 7 | 2 |
| steam3.txt | 0 | 10 | 0 |
| TOTAL | 8 | 88 | 4 |

## Contribuição das vizinhanças

| Vizinhança | Chamadas | Avaliações | Melhorias | Melhorias/1000 avaliações | Tempo (ms) |
|---|---:|---:|---:|---:|---:|
| remocao | 208220 | 3274156 | 27934 | 8.531664 | 14553.310000 |
| substituicao | 179204 | 14398449 | 47474 | 3.297161 | 56311.990000 |
| realocacao | 127077 | 4699342 | 91110 | 19.387821 | 25287.424000 |
| troca | 33959 | 1565152 | 9215 | 5.887607 | 8787.964000 |
| reversao | 23956 | 958483 | 2657 | 2.772089 | 6171.926000 |
| realocacao_bloco | 0 | 0 | 0 | 0.000000 | 0.000000 |
| troca_blocos | 0 | 0 | 0 | 0.000000 | 0.000000 |
| adicao | 20753 | 961155 | 13347 | 13.886418 | 3476.798000 |

## Configuração

| Parâmetro | Valor |
|---|---:|
| repeticoes | 10 |
| semente_inicial | 0 |
| variante | reversao |
| novas_vizinhancas | reversao |
