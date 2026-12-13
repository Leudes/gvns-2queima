#include "Avaliador.h"
#include "AvaliadorPermutacao.h"
#include "GVNS.h"
#include "GVNSPermutacao.h"
#include "Graph.h"
#include "VND.h"
#include "Vizinhancas.h"
#include "VizinhancasPermutacao.h"
#include "heuristica_inicial/HeuristicaInicial.h"

#include <cassert>
#include <array>
#include <chrono>
#include <iostream>
#include <random>
#include <vector>

Graph criar_ciclo(int numero_vertices) {
    Graph grafo;
    for (int vertice = 0; vertice < numero_vertices; vertice++) {
        grafo.addEdge(
            static_cast<std::size_t>(vertice),
            static_cast<std::size_t>((vertice + 1) % numero_vertices));
    }
    return grafo;
}

Graph criar_caminho(int numero_vertices) {
    Graph grafo;
    if (numero_vertices == 1) {
        grafo.addVertex(0);
    }
    for (int vertice = 0; vertice + 1 < numero_vertices; vertice++) {
        grafo.addEdge(
            static_cast<std::size_t>(vertice),
            static_cast<std::size_t>(vertice + 1));
    }
    return grafo;
}

void testar_avaliacao_e_normalizacao() {
    Graph ciclo = criar_ciclo(10);
    Avaliador avaliador(ciclo);

    Solucao completa = avaliador.avaliar({0, 2, 4, 6, 8});
    assert(completa.avaliacao.completa);
    assert(completa.avaliacao.rodadas == 6);
    assert(completa.avaliacao.fontes_usadas == 5);

    Solucao incompleta = avaliador.avaliar({0});
    assert(!incompleta.avaliacao.completa);

    Solucao com_fonte_desnecessaria =
        avaliador.avaliar({0, 2, 4, 6, 8, 1});
    assert(com_fonte_desnecessaria.avaliacao.completa);
    assert(com_fonte_desnecessaria.fontes == completa.fontes);

    Graph um_vertice;
    um_vertice.addVertex(0);
    Solucao direta = Avaliador(um_vertice).avaliar({0});
    assert(direta.avaliacao.completa);
    assert(direta.avaliacao.rodadas == 1);
}

void testar_solucoes_iniciais() {
    Graph ciclo = criar_ciclo(10);
    Avaliador avaliador(ciclo);

    SolucaoInicial por_grau = construir_por_grau_relativo(ciclo);
    SolucaoInicial combinada =
        construir_por_grau_relativo_e_gatilho(ciclo);

    Solucao primeira = avaliador.avaliar(por_grau.fontes_de_queima);
    Solucao segunda = avaliador.avaliar(combinada.fontes_de_queima);

    assert(primeira.avaliacao.completa);
    assert(segunda.avaliacao.completa);
}

void testar_selecao_entre_quatro_construcoes() {
    ParametrosGVNS parametros;
    parametros.limite_avaliacoes_total = 4;

    Graph estrela;
    for (int vertice = 1; vertice <= 4; vertice++) {
        estrela.addEdge(0, vertice);
    }
    ResultadoGVNS resultado_estrela = BuscaGVNS(estrela).executar(parametros, 123);
    assert(resultado_estrela.heuristica_inicial == "folhas_soma");
    assert(resultado_estrela.rodadas_solucao_inicial == 4);
    assert(resultado_estrela.melhor_solucao.fontes == std::vector<int>({1, 2, 3, 4}));
    assert(resultado_estrela.convergencia.front().avaliacoes == 4);
    assert(resultado_estrela.avaliacoes == 4);

    // No triângulo as quatro construções empatam, inclusive nos desempates.
    Graph triangulo = criar_ciclo(3);
    ResultadoGVNS resultado_empate = BuscaGVNS(triangulo).executar(parametros, 123);
    assert(resultado_empate.heuristica_inicial == "folhas_soma");
    assert(resultado_empate.rodadas_solucao_inicial == 3);
}

void testar_vizinhancas_e_vnd() {
    Graph ciclo = criar_ciclo(12);
    Avaliador avaliador(ciclo);
    Vizinhancas vizinhancas(ciclo, avaliador);
    VND vnd(vizinhancas);
    std::mt19937 gerador(17);

    SolucaoInicial inicial = construir_por_grau_relativo(ciclo);
    Solucao solucao = avaliador.avaliar(inicial.fontes_de_queima);
    Solucao antes = solucao;

    auto limite = std::chrono::steady_clock::now() +
        std::chrono::seconds(1);

    const std::array<TipoVizinhanca, 8> tipos = {
        TipoVizinhanca::remocao,
        TipoVizinhanca::substituicao,
        TipoVizinhanca::realocacao,
        TipoVizinhanca::troca,
        TipoVizinhanca::reversao,
        TipoVizinhanca::realocacao_de_bloco,
        TipoVizinhanca::troca_de_blocos,
        TipoVizinhanca::adicao
    };

    for (TipoVizinhanca tipo : tipos) {
        Solucao candidata = solucao;
        unsigned avaliacoes = 0;
        vizinhancas.primeira_melhoria(
            tipo,
            candidata,
            gerador,
            50,
            limite,
            avaliacoes);
        assert(candidata.avaliacao.completa);
        assert(!avaliador.melhor_que(solucao, candidata));
        assert(avaliacoes <= 50);
    }

    ResultadoVND resultado = vnd.melhorar(
        solucao,
        gerador,
        50,
        500,
        limite);

    assert(solucao.avaliacao.completa);
    assert(!avaliador.melhor_que(antes, solucao));
    assert(resultado.avaliacoes <= 500);

    Solucao solucao_ampliada = antes;
    ResultadoVND resultado_ampliado = vnd.melhorar(
        solucao_ampliada,
        gerador,
        50,
        500,
        limite,
        ConjuntoVizinhancas::ampliadas);
    assert(solucao_ampliada.avaliacao.completa);
    assert(!avaliador.melhor_que(antes, solucao_ampliada));
    assert(resultado_ampliado.avaliacoes <= 500);

    for (unsigned intensidade = 1; intensidade <= 5; intensidade++) {
        ResultadoPerturbacao perturbacao = vizinhancas.perturbar(
            solucao,
            intensidade,
            gerador,
            100,
            limite);
        assert(perturbacao.solucao.avaliacao.completa);
        assert(perturbacao.avaliacoes <= 100);
    }
}

void testar_rejeicao_sem_reparo() {
    Graph ciclo = criar_ciclo(10);
    Avaliador avaliador(ciclo);
    Vizinhancas vizinhancas(ciclo, avaliador);
    std::mt19937 gerador(31);

    Solucao solucao = avaliador.avaliar({0, 2, 4, 6, 8});
    std::vector<int> fontes_antes = solucao.fontes;
    unsigned avaliacoes = 0;
    auto limite = std::chrono::steady_clock::now() +
        std::chrono::seconds(1);

    bool aceitou = vizinhancas.primeira_melhoria(
        TipoVizinhanca::remocao,
        solucao,
        gerador,
        20,
        limite,
        avaliacoes);

    assert(!aceitou);
    assert(solucao.fontes == fontes_antes);
    assert(solucao.avaliacao.completa);
}

void testar_gvns_completo() {
    Graph ciclo = criar_ciclo(20);
    Avaliador avaliador(ciclo);

    SolucaoInicial inicial = construir_por_grau_relativo(ciclo);
    Solucao referencia = avaliador.avaliar(inicial.fontes_de_queima);

    ParametrosGVNS parametros;
    parametros.tempo_limite_segundos = 0.05;
    parametros.maior_intensidade = 3;
    parametros.limite_sem_melhoria = 10;
    parametros.avaliacoes_por_vizinhanca = 30;
    parametros.avaliacoes_por_vnd = 200;
    parametros.avaliacoes_vnd_inicial = 100;
    parametros.limite_avaliacoes_total = 600;
    parametros.conjunto_vizinhancas = ConjuntoVizinhancas::com_reversao;

    BuscaGVNS gvns(ciclo);
    ResultadoGVNS resultado = gvns.executar(parametros, 123);

    assert(resultado.melhor_solucao.avaliacao.completa);
    assert(!avaliador.melhor_que(
        referencia,
        resultado.melhor_solucao));
    assert(resultado.avaliacoes >= 2);
    assert(resultado.avaliacoes <= parametros.limite_avaliacoes_total);
    assert(!resultado.motivo_da_parada.empty());
    assert(resultado.tempo_ate_melhor_segundos > 0.0);
    assert(resultado.tempo_ate_melhor_segundos <= resultado.tempo_segundos);
    assert(resultado.convergencia.size() >= 3);
    assert(resultado.convergencia.front().evento == "initial_solution");
    assert(resultado.convergencia.back().evento == "end");
}

void testar_avaliador_de_permutacao() {
    Graph caminho = criar_caminho(5);
    AvaliadorPermutacao avaliador(caminho);

    std::vector<int> permutacao = {1, 3, 2, 0, 4};
    SolucaoPermutacao solucao = avaliador.avaliar(permutacao);

    assert(solucao.avaliacao.completa);
    assert(solucao.avaliacao.rodadas == 4);
    assert(solucao.fontes_usadas == std::vector<int>({1, 3, 0, 4}));
    assert(avaliador.permutacao_valida(solucao.permutacao));
    assert(!avaliador.permutacao_valida({0, 1, 1, 3, 4}));
}

void testar_vizinhancas_de_permutacao() {
    Graph ciclo = criar_ciclo(12);
    AvaliadorPermutacao avaliador(ciclo);
    VizinhancasPermutacao vizinhancas(ciclo, avaliador);
    std::mt19937 gerador(51);
    std::vector<int> ordem = {0, 2, 4, 6, 8, 10, 1, 3, 5, 7, 9, 11};
    SolucaoPermutacao inicial = avaliador.avaliar(ordem);

    const std::array<TipoVizinhancaPermutacao, 5> tipos = {
        TipoVizinhancaPermutacao::realocacao,
        TipoVizinhancaPermutacao::troca,
        TipoVizinhancaPermutacao::reversao,
        TipoVizinhancaPermutacao::insercao_de_bloco,
        TipoVizinhancaPermutacao::troca_de_blocos
    };

    for (TipoVizinhancaPermutacao tipo : tipos) {
        SolucaoPermutacao candidata = inicial;
        unsigned avaliacoes = 0;
        auto limite = std::chrono::steady_clock::now() +
            std::chrono::seconds(1);
        vizinhancas.primeira_melhoria(
            tipo,
            candidata,
            gerador,
            100,
            limite,
            avaliacoes);

        assert(avaliador.permutacao_valida(candidata.permutacao));
        assert(candidata.avaliacao.completa);
        assert(avaliacoes <= 100);
    }

    for (unsigned intensidade = 1; intensidade <= 5; intensidade++) {
        auto limite = std::chrono::steady_clock::now() +
            std::chrono::seconds(1);
        ResultadoPerturbacaoPermutacao perturbacao =
            vizinhancas.perturbar(
                inicial,
                intensidade,
                gerador,
                10,
                limite);
        assert(avaliador.permutacao_valida(
            perturbacao.solucao.permutacao));
        assert(perturbacao.solucao.avaliacao.completa);
        assert(perturbacao.avaliacoes <= 1);
    }
}

void testar_gvns_de_permutacao() {
    Graph ciclo = criar_ciclo(20);
    AvaliadorPermutacao avaliador(ciclo);

    ParametrosGVNS parametros;
    parametros.tempo_limite_segundos = 0.05;
    parametros.maior_intensidade = 3;
    parametros.limite_sem_melhoria = 10;
    parametros.avaliacoes_por_vizinhanca = 30;
    parametros.avaliacoes_por_vnd = 200;
    parametros.avaliacoes_vnd_inicial = 100;
    parametros.limite_avaliacoes_total = 600;

    BuscaGVNSPermutacao gvns(ciclo);
    ResultadoGVNSPermutacao resultado = gvns.executar(parametros, 123);

    assert(resultado.melhor_solucao.avaliacao.completa);
    assert(avaliador.permutacao_valida(
        resultado.melhor_solucao.permutacao));
    assert(resultado.avaliacoes <= parametros.limite_avaliacoes_total);
    assert(resultado.tempo_ate_melhor_segundos > 0.0);
    assert(resultado.tempo_ate_melhor_segundos <= resultado.tempo_segundos);
    assert(resultado.convergencia.size() >= 3);
    assert(resultado.convergencia.front().evento == "initial_solution");
    assert(resultado.convergencia.back().evento == "end");
}

int main() {
    testar_avaliacao_e_normalizacao();
    testar_solucoes_iniciais();
    testar_selecao_entre_quatro_construcoes();
    testar_vizinhancas_e_vnd();
    testar_rejeicao_sem_reparo();
    testar_gvns_completo();
    testar_avaliador_de_permutacao();
    testar_vizinhancas_de_permutacao();
    testar_gvns_de_permutacao();

    std::cout << "Todos os testes do GVNS passaram.\n";
    return 0;
}
