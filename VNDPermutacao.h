#ifndef VND_PERMUTACAO_GVNS_H
#define VND_PERMUTACAO_GVNS_H

#include "Estatisticas.h"
#include "SolucaoPermutacao.h"
#include "VizinhancasPermutacao.h"

#include <array>
#include <chrono>
#include <random>

struct ResultadoVNDPermutacao {
    unsigned avaliacoes = 0;
    unsigned melhorias = 0;
    std::array<EstatisticaVizinhanca,
               quantidade_de_vizinhancas_permutacao>
        por_vizinhanca = {};
};

class VNDPermutacao {
private:
    const VizinhancasPermutacao& vizinhancas;

public:
    explicit VNDPermutacao(
        const VizinhancasPermutacao& vizinhancas_recebidas);

    ResultadoVNDPermutacao melhorar(
        SolucaoPermutacao& solucao,
        std::mt19937& gerador,
        unsigned limite_por_vizinhanca,
        unsigned limite_total,
        const std::chrono::steady_clock::time_point& limite_de_tempo) const;
};

#endif
