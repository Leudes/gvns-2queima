#ifndef VIZINHANCAS_PERMUTACAO_GVNS_H
#define VIZINHANCAS_PERMUTACAO_GVNS_H

#include "AvaliadorPermutacao.h"
#include "Graph.h"
#include "SolucaoPermutacao.h"

#include <array>
#include <chrono>
#include <cstddef>
#include <random>
#include <vector>

enum class TipoVizinhancaPermutacao {
    realocacao,
    troca,
    reversao,
    insercao_de_bloco,
    troca_de_blocos
};

constexpr std::size_t quantidade_de_vizinhancas_permutacao = 5;

std::size_t indice_da_vizinhanca(TipoVizinhancaPermutacao tipo);
const char* nome_da_vizinhanca(TipoVizinhancaPermutacao tipo);

struct ResultadoPerturbacaoPermutacao {
    SolucaoPermutacao solucao;
    unsigned avaliacoes = 0;
    std::array<unsigned, quantidade_de_vizinhancas_permutacao>
        movimentos = {};
};

class VizinhancasPermutacao {
private:
    const Graph& grafo;
    const AvaliadorPermutacao& avaliador;

    bool avaliar_e_aceitar(
        SolucaoPermutacao& atual,
        const std::vector<int>& candidata,
        unsigned& avaliacoes) const;

    bool aplicar_movimento_aleatorio(
        std::vector<int>& permutacao,
        std::mt19937& gerador,
        TipoVizinhancaPermutacao& tipo_aplicado) const;

public:
    VizinhancasPermutacao(
        const Graph& grafo_recebido,
        const AvaliadorPermutacao& avaliador_recebido);

    bool primeira_melhoria(
        TipoVizinhancaPermutacao tipo,
        SolucaoPermutacao& atual,
        std::mt19937& gerador,
        unsigned limite_de_avaliacoes,
        const std::chrono::steady_clock::time_point& limite_de_tempo,
        unsigned& avaliacoes) const;

    ResultadoPerturbacaoPermutacao perturbar(
        const SolucaoPermutacao& atual,
        unsigned intensidade,
        std::mt19937& gerador,
        unsigned limite_de_avaliacoes,
        const std::chrono::steady_clock::time_point& limite_de_tempo) const;
};

#endif
