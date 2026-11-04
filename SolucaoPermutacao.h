#ifndef SOLUCAO_PERMUTACAO_GVNS_H
#define SOLUCAO_PERMUTACAO_GVNS_H

#include "Solucao.h"

#include <vector>

struct SolucaoPermutacao {
    std::vector<int> permutacao;
    std::vector<int> fontes_usadas;
    AvaliacaoSolucao avaliacao;
};

#endif
