#ifndef BUSCA_GVNS_PERMUTACAO_H
#define BUSCA_GVNS_PERMUTACAO_H

#include "AvaliadorPermutacao.h"
#include "Estatisticas.h"
#include "GVNS.h"
#include "SolucaoPermutacao.h"
#include "VNDPermutacao.h"
#include "VizinhancasPermutacao.h"

#include <array>
#include <string>

struct ResultadoGVNSPermutacao {
    SolucaoPermutacao melhor_solucao;
    std::string heuristica_inicial;
    unsigned iteracoes = 0;
    unsigned avaliacoes = 0;
    unsigned melhorias_do_gvns = 0;
    unsigned melhorias_da_busca_local = 0;
    unsigned rodadas_solucao_inicial = 0;
    unsigned rodadas_apos_vnd_inicial = 0;
    std::array<unsigned, quantidade_de_vizinhancas_permutacao>
        movimentos_de_perturbacao = {};
    std::array<EstatisticaVizinhanca,
               quantidade_de_vizinhancas_permutacao>
        estatisticas_das_vizinhancas = {};
    std::string motivo_da_parada;
    double tempo_ate_melhor_segundos = 0.0;
    double tempo_segundos = 0.0;
    std::vector<PontoConvergenciaGVNS> convergencia;
};

class BuscaGVNSPermutacao {
private:
    const Graph& grafo;
    AvaliadorPermutacao avaliador;
    VizinhancasPermutacao vizinhancas;
    VNDPermutacao busca_local;

public:
    explicit BuscaGVNSPermutacao(const Graph& grafo_recebido);

    ResultadoGVNSPermutacao executar(
        const ParametrosGVNS& parametros,
        unsigned long semente) const;
};

#endif
