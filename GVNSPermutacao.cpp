#include "GVNSPermutacao.h"
#include "heuristica_inicial/HeuristicaInicial.h"

#include <algorithm>
#include <chrono>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

std::vector<int> completar_permutacao(
    std::size_t numero_vertices,
    const std::vector<int>& inicio) {

    std::vector<int> permutacao;
    permutacao.reserve(numero_vertices);
    std::vector<unsigned char> inserido(numero_vertices, 0);

    for (int vertice : inicio) {
        if (vertice < 0 ||
            vertice >= static_cast<int>(numero_vertices) ||
            inserido[vertice]) {
            throw std::invalid_argument(
                "A heuristica inicial produziu uma fonte invalida");
        }
        inserido[vertice] = 1;
        permutacao.push_back(vertice);
    }

    for (std::size_t vertice = 0; vertice < numero_vertices; vertice++) {
        if (!inserido[vertice]) {
            permutacao.push_back(static_cast<int>(vertice));
        }
    }
    return permutacao;
}

void acumular_estatisticas(
    std::array<EstatisticaVizinhanca,
               quantidade_de_vizinhancas_permutacao>& destino,
    const std::array<EstatisticaVizinhanca,
                     quantidade_de_vizinhancas_permutacao>& origem) {

    for (std::size_t indice = 0;
         indice < quantidade_de_vizinhancas_permutacao;
         indice++) {
        destino[indice].chamadas += origem[indice].chamadas;
        destino[indice].avaliacoes += origem[indice].avaliacoes;
        destino[indice].melhorias += origem[indice].melhorias;
        destino[indice].tempo_segundos += origem[indice].tempo_segundos;
    }
}

unsigned avaliacoes_restantes(
    unsigned limite,
    unsigned realizadas) {

    if (limite == 0) {
        return std::numeric_limits<unsigned>::max();
    }
    if (realizadas >= limite) {
        return 0;
    }
    return limite - realizadas;
}

}  // namespace

BuscaGVNSPermutacao::BuscaGVNSPermutacao(const Graph& grafo_recebido)
    : grafo(grafo_recebido),
      avaliador(grafo_recebido),
      vizinhancas(grafo_recebido, avaliador),
      busca_local(vizinhancas) {
}

ResultadoGVNSPermutacao BuscaGVNSPermutacao::executar(
    const ParametrosGVNS& parametros,
    unsigned long semente) const {

    if (parametros.tempo_limite_segundos <= 0.0 ||
        parametros.maior_intensidade == 0 ||
        parametros.limite_sem_melhoria == 0 ||
        parametros.avaliacoes_por_vizinhanca == 0 ||
        parametros.avaliacoes_por_vnd == 0 ||
        parametros.avaliacoes_vnd_inicial == 0 ||
        parametros.fracao_tempo_vnd_inicial <= 0.0 ||
        parametros.fracao_tempo_vnd_inicial > 1.0 ||
        (parametros.limite_avaliacoes_total != 0 &&
         parametros.limite_avaliacoes_total < 2)) {
        throw std::invalid_argument(
            "Os parametros do GVNS de permutacao sao invalidos");
    }

    ResultadoGVNSPermutacao resultado;
    std::mt19937 gerador(semente);

    auto inicio = std::chrono::steady_clock::now();
    auto duracao = std::chrono::duration<double>(
        parametros.tempo_limite_segundos);
    auto limite_de_tempo = inicio +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            duracao);

    SolucaoInicial inicial_grau = construir_por_grau_relativo(grafo);
    SolucaoInicial inicial_combinada =
        construir_por_grau_relativo_e_gatilho(grafo);

    SolucaoPermutacao por_grau = avaliador.avaliar(completar_permutacao(
        grafo.getOrder(), inicial_grau.fontes_de_queima));
    SolucaoPermutacao combinada = avaliador.avaliar(completar_permutacao(
        grafo.getOrder(), inicial_combinada.fontes_de_queima));
    resultado.avaliacoes = 2;

    SolucaoPermutacao atual;
    if (avaliador.melhor_que(combinada, por_grau)) {
        atual = std::move(combinada);
        resultado.heuristica_inicial = "grau_relativo_e_gatilho";
    } else {
        atual = std::move(por_grau);
        resultado.heuristica_inicial = "grau_relativo";
    }

    resultado.rodadas_solucao_inicial = atual.avaliacao.rodadas;
    resultado.tempo_ate_melhor_segundos =
        std::chrono::duration<double>(
            std::chrono::steady_clock::now() - inicio).count();
    resultado.convergencia.push_back({
        resultado.tempo_ate_melhor_segundos,
        resultado.iteracoes,
        resultado.avaliacoes,
        atual.avaliacao.rodadas,
        "initial_solution"});
    SolucaoPermutacao antes_do_primeiro_vnd = atual;

    auto duracao_vnd_inicial = std::chrono::duration<double>(
        parametros.tempo_limite_segundos *
        parametros.fracao_tempo_vnd_inicial);
    auto limite_vnd_inicial = inicio +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            duracao_vnd_inicial);
    if (limite_vnd_inicial > limite_de_tempo) {
        limite_vnd_inicial = limite_de_tempo;
    }

    unsigned limite_primeiro_vnd = std::min(
        parametros.avaliacoes_vnd_inicial,
        avaliacoes_restantes(
            parametros.limite_avaliacoes_total,
            resultado.avaliacoes));

    ResultadoVNDPermutacao primeiro_vnd = busca_local.melhorar(
        atual,
        gerador,
        parametros.avaliacoes_por_vizinhanca,
        limite_primeiro_vnd,
        limite_vnd_inicial);
    resultado.avaliacoes += primeiro_vnd.avaliacoes;
    resultado.melhorias_da_busca_local += primeiro_vnd.melhorias;
    acumular_estatisticas(
        resultado.estatisticas_das_vizinhancas,
        primeiro_vnd.por_vizinhanca);
    resultado.rodadas_apos_vnd_inicial = atual.avaliacao.rodadas;

    double tempo_apos_vnd_inicial =
        std::chrono::duration<double>(
            std::chrono::steady_clock::now() - inicio).count();
    if (avaliador.melhor_que(atual, antes_do_primeiro_vnd)) {
        resultado.tempo_ate_melhor_segundos = tempo_apos_vnd_inicial;
    }
    resultado.convergencia.push_back({
        tempo_apos_vnd_inicial,
        resultado.iteracoes,
        resultado.avaliacoes,
        atual.avaliacao.rodadas,
        "initial_vnd"});

    SolucaoPermutacao melhor = atual;
    unsigned sem_melhoria = 0;

    while (std::chrono::steady_clock::now() < limite_de_tempo &&
           sem_melhoria < parametros.limite_sem_melhoria &&
           avaliacoes_restantes(
               parametros.limite_avaliacoes_total,
               resultado.avaliacoes) > 0) {

        unsigned intensidade = 1;

        while (intensidade <= parametros.maior_intensidade &&
               sem_melhoria < parametros.limite_sem_melhoria &&
               std::chrono::steady_clock::now() < limite_de_tempo &&
               avaliacoes_restantes(
                   parametros.limite_avaliacoes_total,
                   resultado.avaliacoes) > 0) {

            resultado.iteracoes++;

            ResultadoPerturbacaoPermutacao perturbacao =
                vizinhancas.perturbar(
                    atual,
                    intensidade,
                    gerador,
                    avaliacoes_restantes(
                        parametros.limite_avaliacoes_total,
                        resultado.avaliacoes),
                    limite_de_tempo);
            resultado.avaliacoes += perturbacao.avaliacoes;
            for (std::size_t indice = 0;
                 indice < quantidade_de_vizinhancas_permutacao;
                 indice++) {
                resultado.movimentos_de_perturbacao[indice] +=
                    perturbacao.movimentos[indice];
            }

            SolucaoPermutacao candidata = std::move(perturbacao.solucao);
            if (candidata.permutacao == atual.permutacao) {
                intensidade++;
                continue;
            }

            unsigned limite_vnd = std::min(
                parametros.avaliacoes_por_vnd,
                avaliacoes_restantes(
                    parametros.limite_avaliacoes_total,
                    resultado.avaliacoes));
            ResultadoVNDPermutacao resultado_vnd = busca_local.melhorar(
                candidata,
                gerador,
                parametros.avaliacoes_por_vizinhanca,
                limite_vnd,
                limite_de_tempo);
            resultado.avaliacoes += resultado_vnd.avaliacoes;
            resultado.melhorias_da_busca_local +=
                resultado_vnd.melhorias;
            acumular_estatisticas(
                resultado.estatisticas_das_vizinhancas,
                resultado_vnd.por_vizinhanca);

            if (avaliador.melhor_que(candidata, atual)) {
                atual = std::move(candidata);
                resultado.melhorias_do_gvns++;
                sem_melhoria = 0;
                intensidade = 1;

                if (avaliador.melhor_que(atual, melhor)) {
                    melhor = atual;
                    resultado.tempo_ate_melhor_segundos =
                        std::chrono::duration<double>(
                            std::chrono::steady_clock::now() - inicio).count();
                    resultado.convergencia.push_back({
                        resultado.tempo_ate_melhor_segundos,
                        resultado.iteracoes,
                        resultado.avaliacoes,
                        melhor.avaliacao.rodadas,
                        "improvement"});
                }
            } else {
                sem_melhoria++;
                intensidade++;
            }
        }
    }

    auto fim = std::chrono::steady_clock::now();
    resultado.tempo_segundos =
        std::chrono::duration<double>(fim - inicio).count();

    resultado.convergencia.push_back({
        resultado.tempo_segundos,
        resultado.iteracoes,
        resultado.avaliacoes,
        melhor.avaliacao.rodadas,
        "end"});

    if (fim >= limite_de_tempo) {
        resultado.motivo_da_parada = "time_limit";
    } else if (parametros.limite_avaliacoes_total != 0 &&
        resultado.avaliacoes >= parametros.limite_avaliacoes_total) {
        resultado.motivo_da_parada = "evaluation_limit";
    } else if (sem_melhoria >= parametros.limite_sem_melhoria) {
        resultado.motivo_da_parada = "stagnation";
    } else {
        resultado.motivo_da_parada = "completed";
    }

    resultado.melhor_solucao = std::move(melhor);
    return resultado;
}
