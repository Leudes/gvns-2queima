# Teste de escalabilidade do GVNS

Mede o GVNS de fontes com reversão nos grafos `n4000_d24` e `psmigr_3`; o algoritmo seleciona a melhor das duas heurísticas iniciais para cada grafo.

| Grafo | Vértices | Arestas | Heurística inicial | Execuções | Fitness médio | Melhor fitness | Tempo médio (s) |
|---|---:|---:|---:|---:|---:|---:|---:|
| harwell_boeing__psmigr_3.txt | 3140 | 410781 | grau_relativo | 1 | 4.000 | 4 | 60.000984 |
| random__gilbert_n4000_d24_r1.txt | 4000 | 51971 | grau_relativo_e_gatilho | 1 | 8.000 | 8 | 60.000204 |
