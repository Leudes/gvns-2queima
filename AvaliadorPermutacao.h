#ifndef AVALIADOR_PERMUTACAO_GVNS_H
#define AVALIADOR_PERMUTACAO_GVNS_H

#include "Avaliador.h"
#include "Graph.h"
#include "SolucaoPermutacao.h"

#include <vector>

class AvaliadorPermutacao {
private:
    const Graph& grafo;
    Avaliador avaliador;

public:
    explicit AvaliadorPermutacao(const Graph& grafo_recebido);

    bool permutacao_valida(const std::vector<int>& permutacao) const;

    AvaliacaoSolucao avaliar_valor(
        const std::vector<int>& permutacao) const;

    SolucaoPermutacao avaliar(
        const std::vector<int>& permutacao) const;

    bool melhor_que(
        const AvaliacaoSolucao& candidata,
        const AvaliacaoSolucao& referencia) const;

    bool melhor_que(
        const SolucaoPermutacao& candidata,
        const SolucaoPermutacao& referencia) const;
};

#endif
