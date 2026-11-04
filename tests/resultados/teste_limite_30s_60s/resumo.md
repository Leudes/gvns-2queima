# Comparação dos limites de 30 e 60 segundos

Compara os dois limites de tempo em sete grafos representativos e três sementes, com seleção entre as duas heurísticas iniciais e os valores máximos dos domínios propostos para o irace.

| Grafo | Limite (s) | Heurística inicial | Execuções | Fitness médio | Melhor fitness | Tempo médio (s) | Tempo médio até a melhor (s) |
|---|---:|---:|---:|---:|---:|---:|---:|
| dimacs10__dolphins.txt | 30 | grau_relativo_e_gatilho | 3 | 11.000 | 11 | 4.365490 | 0.030717 |
| harwell_boeing__lshp3466.txt | 30 | grau_relativo | 3 | 34.667 | 33 | 30.000043 | 27.012140 |
| harwell_boeing__psmigr_3.txt | 30 | grau_relativo | 3 | 4.000 | 4 | 30.002043 | 0.000000 |
| random__gilbert_n4000_d3_r1.txt | 30 | grau_relativo_e_gatilho | 3 | 125.667 | 125 | 30.000088 | 30.000088 |
| random__gilbert_n500_d24_r1.txt | 30 | grau_relativo | 3 | 6.000 | 6 | 30.000027 | 17.423064 |
| snap__bitcoin-alpha.txt | 30 | grau_relativo_e_gatilho | 3 | 1386.000 | 1386 | 30.000062 | 29.941296 |
| snap__email-Eu-core.txt | 30 | grau_relativo | 3 | 95.000 | 95 | 30.000039 | 18.866151 |
| dimacs10__dolphins.txt | 60 | grau_relativo_e_gatilho | 3 | 11.000 | 11 | 4.281656 | 0.030525 |
| harwell_boeing__lshp3466.txt | 60 | grau_relativo | 3 | 33.333 | 33 | 60.000084 | 47.857682 |
| harwell_boeing__psmigr_3.txt | 60 | grau_relativo | 3 | 4.000 | 4 | 60.001160 | 0.000000 |
| random__gilbert_n4000_d3_r1.txt | 60 | grau_relativo_e_gatilho | 3 | 125.000 | 124 | 60.000083 | 58.140550 |
| random__gilbert_n500_d24_r1.txt | 60 | grau_relativo | 3 | 6.000 | 6 | 60.000033 | 31.898214 |
| snap__bitcoin-alpha.txt | 60 | grau_relativo_e_gatilho | 3 | 1386.000 | 1386 | 60.000076 | 59.871462 |
| snap__email-Eu-core.txt | 60 | grau_relativo | 3 | 95.000 | 95 | 60.000064 | 31.878739 |
