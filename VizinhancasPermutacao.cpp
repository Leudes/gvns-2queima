#include "VizinhancasPermutacao.h"

#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

namespace {

std::vector<int> criar_ordem_aleatoria(
    int quantidade,
    std::mt19937& gerador) {

    std::vector<int> ordem(static_cast<std::size_t>(quantidade));
    std::iota(ordem.begin(), ordem.end(), 0);
    std::shuffle(ordem.begin(), ordem.end(), gerador);
    return ordem;
}

bool tempo_esgotado(
    const std::chrono::steady_clock::time_point& limite) {
    return std::chrono::steady_clock::now() >= limite;
}

// Move um bloco mantendo sua ordem interna. O destino indica a posicao
// inicial do bloco depois do movimento.
void mover_bloco(
    std::vector<int>& permutacao,
    int origem,
    int destino,
    int tamanho) {

    if (origem == destino) {
        return;
    }

    if (origem < destino) {
        std::rotate(
            permutacao.begin() + origem,
            permutacao.begin() + origem + tamanho,
            permutacao.begin() + destino + tamanho);
    } else {
        std::rotate(
            permutacao.begin() + destino,
            permutacao.begin() + origem,
            permutacao.begin() + origem + tamanho);
    }
}

}  // namespace

std::size_t indice_da_vizinhanca(TipoVizinhancaPermutacao tipo) {
    return static_cast<std::size_t>(tipo);
}

const char* nome_da_vizinhanca(TipoVizinhancaPermutacao tipo) {
    switch (tipo) {
        case TipoVizinhancaPermutacao::realocacao:
            return "realocacao";
        case TipoVizinhancaPermutacao::troca:
            return "troca";
        case TipoVizinhancaPermutacao::reversao:
            return "reversao";
        case TipoVizinhancaPermutacao::insercao_de_bloco:
            return "insercao_bloco";
        case TipoVizinhancaPermutacao::troca_de_blocos:
            return "troca_blocos";
    }
    return "desconhecida";
}

VizinhancasPermutacao::VizinhancasPermutacao(
    const Graph& grafo_recebido,
    const AvaliadorPermutacao& avaliador_recebido)
    : grafo(grafo_recebido),
      avaliador(avaliador_recebido) {
}

bool VizinhancasPermutacao::avaliar_e_aceitar(
    SolucaoPermutacao& atual,
    const std::vector<int>& candidata,
    unsigned& avaliacoes) const {

    AvaliacaoSolucao avaliacao = avaliador.avaliar_valor(candidata);
    avaliacoes++;

    if (!avaliador.melhor_que(avaliacao, atual.avaliacao)) {
        return false;
    }

    atual = avaliador.avaliar(candidata);
    return true;
}

bool VizinhancasPermutacao::primeira_melhoria(
    TipoVizinhancaPermutacao tipo,
    SolucaoPermutacao& atual,
    std::mt19937& gerador,
    unsigned limite_de_avaliacoes,
    const std::chrono::steady_clock::time_point& limite_de_tempo,
    unsigned& avaliacoes) const {

    if (limite_de_avaliacoes == 0 || tempo_esgotado(limite_de_tempo)) {
        return false;
    }

    const unsigned inicio_das_avaliacoes = avaliacoes;
    const int tamanho = static_cast<int>(atual.permutacao.size());
    std::vector<int> candidata = atual.permutacao;
    std::vector<int> posicoes = criar_ordem_aleatoria(tamanho, gerador);

    auto pode_avaliar = [&]() {
        return avaliacoes - inicio_das_avaliacoes < limite_de_avaliacoes &&
            !tempo_esgotado(limite_de_tempo);
    };

    if (tipo == TipoVizinhancaPermutacao::realocacao) {
        for (int origem : posicoes) {
            for (int destino : posicoes) {
                if (origem == destino) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                mover_bloco(candidata, origem, destino, 1);
                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }
                mover_bloco(candidata, destino, origem, 1);
            }
        }
        return false;
    }

    if (tipo == TipoVizinhancaPermutacao::troca) {
        for (int primeira : posicoes) {
            for (int segunda : posicoes) {
                if (primeira >= segunda) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                std::swap(candidata[primeira], candidata[segunda]);
                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }
                std::swap(candidata[primeira], candidata[segunda]);
            }
        }
        return false;
    }

    if (tipo == TipoVizinhancaPermutacao::reversao) {
        for (int primeira : posicoes) {
            for (int segunda : posicoes) {
                if (primeira >= segunda || segunda - primeira < 2) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                std::reverse(
                    candidata.begin() + primeira,
                    candidata.begin() + segunda + 1);
                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }
                std::reverse(
                    candidata.begin() + primeira,
                    candidata.begin() + segunda + 1);
            }
        }
        return false;
    }

    if (tamanho < 2) {
        return false;
    }

    std::vector<int> inicios_de_bloco =
        criar_ordem_aleatoria(tamanho - 1, gerador);

    if (tipo == TipoVizinhancaPermutacao::insercao_de_bloco) {
        for (int origem : inicios_de_bloco) {
            for (int destino : inicios_de_bloco) {
                if (origem == destino) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                mover_bloco(candidata, origem, destino, 2);
                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }
                mover_bloco(candidata, destino, origem, 2);
            }
        }
        return false;
    }

    for (int primeiro : inicios_de_bloco) {
        for (int segundo : inicios_de_bloco) {
            if (primeiro >= segundo || segundo - primeiro < 2) {
                continue;
            }
            if (!pode_avaliar()) {
                return false;
            }

            std::swap(candidata[primeiro], candidata[segundo]);
            std::swap(candidata[primeiro + 1], candidata[segundo + 1]);
            if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                return true;
            }
            std::swap(candidata[primeiro], candidata[segundo]);
            std::swap(candidata[primeiro + 1], candidata[segundo + 1]);
        }
    }
    return false;
}

bool VizinhancasPermutacao::aplicar_movimento_aleatorio(
    std::vector<int>& permutacao,
    std::mt19937& gerador,
    TipoVizinhancaPermutacao& tipo_aplicado) const {

    const int tamanho = static_cast<int>(permutacao.size());

    for (int tentativa = 0; tentativa < 20; tentativa++) {
        std::uniform_int_distribution<int> escolher_tipo(0, 4);
        int tipo = escolher_tipo(gerador);

        if ((tipo == 0 || tipo == 1) && tamanho > 1) {
            std::uniform_int_distribution<int> escolher(0, tamanho - 1);
            int primeira = escolher(gerador);
            int segunda = escolher(gerador);
            if (primeira == segunda) {
                continue;
            }

            if (tipo == 0) {
                mover_bloco(permutacao, primeira, segunda, 1);
                tipo_aplicado = TipoVizinhancaPermutacao::realocacao;
            } else {
                std::swap(permutacao[primeira], permutacao[segunda]);
                tipo_aplicado = TipoVizinhancaPermutacao::troca;
            }
            return true;
        }

        if (tipo == 2 && tamanho >= 3) {
            std::uniform_int_distribution<int> escolher(0, tamanho - 1);
            int primeira = escolher(gerador);
            int segunda = escolher(gerador);
            if (primeira > segunda) {
                std::swap(primeira, segunda);
            }
            if (segunda - primeira < 2) {
                continue;
            }

            std::reverse(
                permutacao.begin() + primeira,
                permutacao.begin() + segunda + 1);
            tipo_aplicado = TipoVizinhancaPermutacao::reversao;
            return true;
        }

        if (tipo == 3 && tamanho >= 3) {
            std::uniform_int_distribution<int> escolher(0, tamanho - 2);
            int origem = escolher(gerador);
            int destino = escolher(gerador);
            if (origem == destino) {
                continue;
            }

            mover_bloco(permutacao, origem, destino, 2);
            tipo_aplicado = TipoVizinhancaPermutacao::insercao_de_bloco;
            return true;
        }

        if (tipo == 4 && tamanho >= 4) {
            std::uniform_int_distribution<int> escolher(0, tamanho - 2);
            int primeiro = escolher(gerador);
            int segundo = escolher(gerador);
            if (primeiro > segundo) {
                std::swap(primeiro, segundo);
            }
            if (segundo - primeiro < 2) {
                continue;
            }

            std::swap(permutacao[primeiro], permutacao[segundo]);
            std::swap(permutacao[primeiro + 1], permutacao[segundo + 1]);
            tipo_aplicado = TipoVizinhancaPermutacao::troca_de_blocos;
            return true;
        }
    }

    return false;
}

ResultadoPerturbacaoPermutacao VizinhancasPermutacao::perturbar(
    const SolucaoPermutacao& atual,
    unsigned intensidade,
    std::mt19937& gerador,
    unsigned limite_de_avaliacoes,
    const std::chrono::steady_clock::time_point& limite_de_tempo) const {

    ResultadoPerturbacaoPermutacao resultado;
    resultado.solucao = atual;

    if (limite_de_avaliacoes == 0 || tempo_esgotado(limite_de_tempo)) {
        return resultado;
    }

    for (int tentativa = 0;
         tentativa < 20 && !tempo_esgotado(limite_de_tempo);
         tentativa++) {

        std::vector<int> candidata = atual.permutacao;
        std::array<unsigned, quantidade_de_vizinhancas_permutacao>
            movimentos = {};
        bool modificou = false;

        for (unsigned movimento = 0; movimento < intensidade; movimento++) {
            TipoVizinhancaPermutacao tipo =
                TipoVizinhancaPermutacao::troca;
            if (aplicar_movimento_aleatorio(candidata, gerador, tipo)) {
                movimentos[indice_da_vizinhanca(tipo)]++;
                modificou = true;
            }
        }

        if (!modificou || candidata == atual.permutacao) {
            continue;
        }

        // Toda candidata e uma permutacao completa; logo sempre produz uma
        // sequencia de queima valida, como no decoder V6 do BRKGA.
        resultado.solucao = avaliador.avaliar(candidata);
        resultado.avaliacoes = 1;
        resultado.movimentos = movimentos;
        return resultado;
    }

    return resultado;
}
