#include "AvaliadorPermutacao.h"

#include <cstddef>
#include <stdexcept>
#include <utility>
#include <vector>

AvaliadorPermutacao::AvaliadorPermutacao(const Graph& grafo_recebido)
    : grafo(grafo_recebido),
      avaliador(grafo_recebido) {
}

bool AvaliadorPermutacao::permutacao_valida(
    const std::vector<int>& permutacao) const {

    if (permutacao.size() != grafo.getOrder()) {
        return false;
    }

    std::vector<unsigned char> encontrado(grafo.getOrder(), 0);
    for (int vertice : permutacao) {
        if (vertice < 0 ||
            vertice >= static_cast<int>(grafo.getOrder()) ||
            encontrado[vertice]) {
            return false;
        }
        encontrado[vertice] = 1;
    }
    return true;
}

AvaliacaoSolucao AvaliadorPermutacao::avaliar_valor(
    const std::vector<int>& permutacao) const {
    return avaliador.avaliar_valor(permutacao);
}

SolucaoPermutacao AvaliadorPermutacao::avaliar(
    const std::vector<int>& permutacao) const {

    if (!permutacao_valida(permutacao)) {
        throw std::invalid_argument(
            "A solucao nao e uma permutacao de todos os vertices");
    }

    Solucao avaliada = avaliador.avaliar(permutacao);
    SolucaoPermutacao solucao;
    solucao.permutacao = permutacao;
    solucao.fontes_usadas = std::move(avaliada.fontes);
    solucao.avaliacao = avaliada.avaliacao;
    return solucao;
}

bool AvaliadorPermutacao::melhor_que(
    const AvaliacaoSolucao& candidata,
    const AvaliacaoSolucao& referencia) const {
    return avaliador.melhor_que(candidata, referencia);
}

bool AvaliadorPermutacao::melhor_que(
    const SolucaoPermutacao& candidata,
    const SolucaoPermutacao& referencia) const {
    return melhor_que(candidata.avaliacao, referencia.avaliacao);
}
