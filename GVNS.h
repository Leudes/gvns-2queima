#ifndef BUSCA_GVNS_H
#define BUSCA_GVNS_H

#include "Avaliador.h"
#include "Solucao.h"
#include "VND.h"
#include "Vizinhancas.h"

#include <array>
#include <string>
#include <vector>

struct PontoConvergenciaGVNS {
    double tempo_segundos = 0.0;
    unsigned iteracoes = 0;
    unsigned avaliacoes = 0;
    int melhor_valor = 0;
    std::string evento;
};

struct ParametrosGVNS {
    double tempo_limite_segundos = 300.0;
    unsigned maior_intensidade = 5;
    unsigned limite_sem_melhoria = 100;
    unsigned avaliacoes_por_vizinhanca = 100;
    unsigned avaliacoes_por_vnd = 2000;
    unsigned avaliacoes_vnd_inicial = 1000;
    unsigned limite_avaliacoes_total = 0;
    double fracao_tempo_vnd_inicial = 0.25;
    ConjuntoVizinhancas conjunto_vizinhancas =
        ConjuntoVizinhancas::basicas;
};

struct ResultadoGVNS {
    Solucao melhor_solucao;
    std::string heuristica_inicial;
    unsigned iteracoes = 0;
    unsigned avaliacoes = 0;
    unsigned melhorias_do_gvns = 0;
    unsigned melhorias_da_busca_local = 0;
    unsigned rodadas_solucao_inicial = 0;
    unsigned rodadas_apos_vnd_inicial = 0;
    unsigned perturbacoes_invalidas = 0;
    std::array<unsigned, quantidade_de_vizinhancas>
        movimentos_de_perturbacao = {};
    std::array<EstatisticaVizinhanca, quantidade_de_vizinhancas>
        estatisticas_das_vizinhancas = {};
    std::string motivo_da_parada;
    double tempo_ate_melhor_segundos = 0.0;
    double tempo_segundos = 0.0;
    std::vector<PontoConvergenciaGVNS> convergencia;
};

class BuscaGVNS {
private:
    const Graph& grafo;
    Avaliador avaliador;
    Vizinhancas vizinhancas;
    VND busca_local;

public:
    explicit BuscaGVNS(const Graph& grafo_recebido);

    ResultadoGVNS executar(
        const ParametrosGVNS& parametros,
        unsigned long semente) const;
};

#endif
