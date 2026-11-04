#include "VNDPermutacao.h"

#include <algorithm>
#include <array>

VNDPermutacao::VNDPermutacao(
    const VizinhancasPermutacao& vizinhancas_recebidas)
    : vizinhancas(vizinhancas_recebidas) {
}

ResultadoVNDPermutacao VNDPermutacao::melhorar(
    SolucaoPermutacao& solucao,
    std::mt19937& gerador,
    unsigned limite_por_vizinhanca,
    unsigned limite_total,
    const std::chrono::steady_clock::time_point& limite_de_tempo) const {

    ResultadoVNDPermutacao resultado;

    // Insercao e troca aparecem com frequencia entre as melhores estruturas
    // para problemas representados por permutacoes. Depois entram movimentos
    // progressivamente mais amplos para diversificar a busca.
    const std::array<TipoVizinhancaPermutacao, 5> ordem = {
        TipoVizinhancaPermutacao::realocacao,
        TipoVizinhancaPermutacao::troca,
        TipoVizinhancaPermutacao::reversao,
        TipoVizinhancaPermutacao::insercao_de_bloco,
        TipoVizinhancaPermutacao::troca_de_blocos
    };

    std::size_t vizinhanca_atual = 0;

    while (vizinhanca_atual < ordem.size() &&
           resultado.avaliacoes < limite_total &&
           std::chrono::steady_clock::now() < limite_de_tempo) {

        unsigned limite_desta_busca = std::min(
            limite_por_vizinhanca,
            limite_total - resultado.avaliacoes);
        TipoVizinhancaPermutacao tipo = ordem[vizinhanca_atual];
        std::size_t indice = indice_da_vizinhanca(tipo);
        unsigned avaliacoes_antes = resultado.avaliacoes;
        auto inicio = std::chrono::steady_clock::now();

        bool melhorou = vizinhancas.primeira_melhoria(
            tipo,
            solucao,
            gerador,
            limite_desta_busca,
            limite_de_tempo,
            resultado.avaliacoes);

        auto fim = std::chrono::steady_clock::now();
        EstatisticaVizinhanca& estatistica =
            resultado.por_vizinhanca[indice];
        estatistica.chamadas++;
        estatistica.avaliacoes +=
            resultado.avaliacoes - avaliacoes_antes;
        estatistica.tempo_segundos +=
            std::chrono::duration<double>(fim - inicio).count();

        if (melhorou) {
            resultado.melhorias++;
            estatistica.melhorias++;
            vizinhanca_atual = 0;
        } else {
            vizinhanca_atual++;
        }
    }

    return resultado;
}
