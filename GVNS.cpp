#include "GVNS.h"
#include "heuristica_inicial/HeuristicaInicial.h"

#include <chrono>
#include <algorithm>
#include <limits>
#include <random>
#include <stdexcept>
#include <utility>

BuscaGVNS::BuscaGVNS(const Graph& grafo_recebido)
    : grafo(grafo_recebido),
      avaliador(grafo_recebido),
      vizinhancas(grafo_recebido, avaliador),
      busca_local(vizinhancas) {
}

namespace {

void acumular_estatisticas(
    std::array<EstatisticaVizinhanca, quantidade_de_vizinhancas>& destino,
    const std::array<EstatisticaVizinhanca, quantidade_de_vizinhancas>& origem) {

    for (std::size_t indice = 0;
         indice < quantidade_de_vizinhancas;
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

ResultadoGVNS BuscaGVNS::executar(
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
         parametros.limite_avaliacoes_total < 4)) {
        throw std::invalid_argument(
            "Todos os parametros do GVNS devem ser maiores que zero");
    }

    ResultadoGVNS resultado;
    std::mt19937 gerador(semente);

    auto inicio = std::chrono::steady_clock::now();
    auto duracao = std::chrono::duration<double>(
        parametros.tempo_limite_segundos);
    auto limite_de_tempo = inicio +
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(
            duracao);

    SolucaoInicial inicial_folhas = construir_por_folhas_e_soma(grafo);
    Solucao atual = avaliador.avaliar(inicial_folhas.fontes_de_queima);
    resultado.heuristica_inicial = "folhas_soma";
    resultado.avaliacoes++;

    // Em empate completo, fica a primeira construção na ordem de avaliação.
    using Construtor = SolucaoInicial (*)(const Graph&);
    const std::pair<const char*, Construtor> demais_construcoes[] = {
        {"grau_relativo", construir_por_grau_relativo},
        {"grau_relativo_e_gatilho", construir_por_grau_relativo_e_gatilho},
        {"soma_grau_relativo_e_gatilho", construir_por_soma_de_grau_e_gatilho},
    };
    for (auto [nome, construir] : demais_construcoes) {
        SolucaoInicial inicial = construir(grafo);
        Solucao candidata = avaliador.avaliar(inicial.fontes_de_queima);
        resultado.avaliacoes++;
        if (avaliador.melhor_que(candidata, atual)) {
            atual = std::move(candidata);
            resultado.heuristica_inicial = nome;
        }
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
    Solucao antes_do_primeiro_vnd = atual;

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

    ResultadoVND primeiro_vnd = busca_local.melhorar(
        atual,
        gerador,
        parametros.avaliacoes_por_vizinhanca,
        limite_primeiro_vnd,
        limite_vnd_inicial,
        parametros.conjunto_vizinhancas);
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

    Solucao melhor = atual;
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

            ResultadoPerturbacao perturbacao = vizinhancas.perturbar(
                atual,
                intensidade,
                gerador,
                avaliacoes_restantes(
                    parametros.limite_avaliacoes_total,
                    resultado.avaliacoes),
                limite_de_tempo);
            resultado.avaliacoes += perturbacao.avaliacoes;
            resultado.perturbacoes_invalidas +=
                perturbacao.tentativas_invalidas;
            for (std::size_t indice = 0;
                 indice < quantidade_de_vizinhancas;
                 indice++) {
                resultado.movimentos_de_perturbacao[indice] +=
                    perturbacao.movimentos[indice];
            }

            Solucao candidata = std::move(perturbacao.solucao);

            if (candidata.fontes == atual.fontes) {
                // Nao houve uma solucao perturbada valida. Isso e registrado,
                // mas nao conta como uma solucao completa sem melhoria.
                intensidade++;
                continue;
            }

            unsigned limite_vnd = std::min(
                parametros.avaliacoes_por_vnd,
                avaliacoes_restantes(
                    parametros.limite_avaliacoes_total,
                    resultado.avaliacoes));
            ResultadoVND resultado_vnd = busca_local.melhorar(
                candidata,
                gerador,
                parametros.avaliacoes_por_vizinhanca,
                limite_vnd,
                limite_de_tempo,
                parametros.conjunto_vizinhancas);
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
