#include "VND.h"

#include <algorithm>
#include <array>

VND::VND(const Vizinhancas& vizinhancas_recebidas)
    : vizinhancas(vizinhancas_recebidas) {
}

ResultadoVND VND::melhorar(
    Solucao& solucao,
    std::mt19937& gerador,
    unsigned limite_por_vizinhanca,
    unsigned limite_total,
    const std::chrono::steady_clock::time_point& limite_de_tempo,
    ConjuntoVizinhancas conjunto) const {

    ResultadoVND resultado;

    std::vector<TipoVizinhanca> ordem = {
        TipoVizinhanca::remocao,
        TipoVizinhanca::substituicao,
        TipoVizinhanca::realocacao,
        TipoVizinhanca::troca
    };

    if (conjunto != ConjuntoVizinhancas::basicas) {
        ordem.push_back(TipoVizinhanca::reversao);
    }
    if (conjunto == ConjuntoVizinhancas::ampliadas) {
        ordem.push_back(TipoVizinhanca::realocacao_de_bloco);
        ordem.push_back(TipoVizinhanca::troca_de_blocos);
    }
    ordem.push_back(TipoVizinhanca::adicao);

    std::size_t vizinhanca_atual = 0;

    while (vizinhanca_atual < ordem.size() &&
           resultado.avaliacoes < limite_total &&
           std::chrono::steady_clock::now() < limite_de_tempo) {

        unsigned avaliacoes_restantes =
            limite_total - resultado.avaliacoes;
        unsigned limite_desta_busca = std::min(
            limite_por_vizinhanca,
            avaliacoes_restantes);

        TipoVizinhanca tipo = ordem[vizinhanca_atual];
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
