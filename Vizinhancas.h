#ifndef VIZINHANCAS_GVNS_H
#define VIZINHANCAS_GVNS_H

#include "Avaliador.h"
#include "Graph.h"
#include "Solucao.h"

#include <chrono>
#include <array>
#include <cstddef>
#include <random>
#include <vector>

enum class TipoVizinhanca {
    remocao,
    substituicao,
    realocacao,
    troca,
    reversao,
    realocacao_de_bloco,
    troca_de_blocos,
    adicao
};

constexpr std::size_t quantidade_de_vizinhancas = 8;

std::size_t indice_da_vizinhanca(TipoVizinhanca tipo);
const char* nome_da_vizinhanca(TipoVizinhanca tipo);

struct ResultadoPerturbacao {
    Solucao solucao;
    unsigned avaliacoes = 0;
    unsigned tentativas_invalidas = 0;
    std::array<unsigned, quantidade_de_vizinhancas> movimentos = {};
};

class Vizinhancas {
private:
    const Graph& grafo;
    const Avaliador& avaliador;

    bool avaliar_e_aceitar(
        Solucao& atual,
        const std::vector<int>& novas_fontes,
        unsigned& avaliacoes) const;

    bool aplicar_movimento_aleatorio(
        std::vector<int>& fontes,
        std::mt19937& gerador,
        TipoVizinhanca& tipo_aplicado) const;

public:
    Vizinhancas(
        const Graph& grafo_recebido,
        const Avaliador& avaliador_recebido);

    bool primeira_melhoria(
        TipoVizinhanca tipo,
        Solucao& atual,
        std::mt19937& gerador,
        unsigned limite_de_avaliacoes,
        const std::chrono::steady_clock::time_point& limite_de_tempo,
        unsigned& avaliacoes) const;

    ResultadoPerturbacao perturbar(
        const Solucao& atual,
        unsigned intensidade,
        std::mt19937& gerador,
        unsigned limite_de_avaliacoes,
        const std::chrono::steady_clock::time_point& limite_de_tempo) const;
};

#endif
