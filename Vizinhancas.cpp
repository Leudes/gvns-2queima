#include "Vizinhancas.h"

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

std::vector<int> vertices_fora_da_solucao(
    std::size_t numero_vertices,
    const std::vector<int>& fontes,
    std::mt19937& gerador) {

    std::vector<unsigned char> esta_na_solucao(numero_vertices, 0);
    for (int vertice : fontes) {
        esta_na_solucao[vertice] = 1;
    }

    std::vector<int> vertices;
    for (std::size_t vertice = 0; vertice < numero_vertices; vertice++) {
        if (!esta_na_solucao[vertice]) {
            vertices.push_back(static_cast<int>(vertice));
        }
    }

    std::shuffle(vertices.begin(), vertices.end(), gerador);
    return vertices;
}

bool tempo_esgotado(
    const std::chrono::steady_clock::time_point& limite) {
    return std::chrono::steady_clock::now() >= limite;
}

// Move um bloco mantendo sua ordem interna. O destino representa a posicao
// inicial ocupada pelo bloco depois do movimento.
void mover_bloco(
    std::vector<int>& sequencia,
    int origem,
    int destino,
    int tamanho) {

    if (origem == destino) {
        return;
    }

    if (origem < destino) {
        std::rotate(
            sequencia.begin() + origem,
            sequencia.begin() + origem + tamanho,
            sequencia.begin() + destino + tamanho);
    } else {
        std::rotate(
            sequencia.begin() + destino,
            sequencia.begin() + origem,
            sequencia.begin() + origem + tamanho);
    }
}

}  // namespace

std::size_t indice_da_vizinhanca(TipoVizinhanca tipo) {
    return static_cast<std::size_t>(tipo);
}

const char* nome_da_vizinhanca(TipoVizinhanca tipo) {
    switch (tipo) {
        case TipoVizinhanca::remocao:
            return "remocao";
        case TipoVizinhanca::substituicao:
            return "substituicao";
        case TipoVizinhanca::realocacao:
            return "realocacao";
        case TipoVizinhanca::troca:
            return "troca";
        case TipoVizinhanca::reversao:
            return "reversao";
        case TipoVizinhanca::realocacao_de_bloco:
            return "realocacao_bloco";
        case TipoVizinhanca::troca_de_blocos:
            return "troca_blocos";
        case TipoVizinhanca::adicao:
            return "adicao";
    }
    return "desconhecida";
}

Vizinhancas::Vizinhancas(
    const Graph& grafo_recebido,
    const Avaliador& avaliador_recebido)
    : grafo(grafo_recebido),
      avaliador(avaliador_recebido) {
}

bool Vizinhancas::avaliar_e_aceitar(
    Solucao& atual,
    const std::vector<int>& novas_fontes,
    unsigned& avaliacoes) const {

    AvaliacaoSolucao avaliacao = avaliador.avaliar_valor(novas_fontes);
    avaliacoes++;

    // Nao ha reparo: uma sequencia incompleta e simplesmente rejeitada.
    if (!avaliacao.completa ||
        !avaliador.melhor_que(avaliacao, atual.avaliacao)) {
        return false;
    }

    // A sequencia normalizada so e construida quando houve melhoria. Assim,
    // os vizinhos rejeitados nao alocam um novo vetor de fontes.
    atual = avaliador.avaliar(novas_fontes);
    return true;
}

bool Vizinhancas::primeira_melhoria(
    TipoVizinhanca tipo,
    Solucao& atual,
    std::mt19937& gerador,
    unsigned limite_de_avaliacoes,
    const std::chrono::steady_clock::time_point& limite_de_tempo,
    unsigned& avaliacoes) const {

    if (limite_de_avaliacoes == 0 || tempo_esgotado(limite_de_tempo)) {
        return false;
    }

    const unsigned inicio_das_avaliacoes = avaliacoes;
    const int quantidade_fontes = static_cast<int>(atual.fontes.size());
    std::vector<int> candidata = atual.fontes;
    std::vector<int> posicoes =
        criar_ordem_aleatoria(quantidade_fontes, gerador);

    auto pode_avaliar = [&]() {
        return avaliacoes - inicio_das_avaliacoes < limite_de_avaliacoes &&
            !tempo_esgotado(limite_de_tempo);
    };

    if (tipo == TipoVizinhanca::remocao) {
        for (int posicao : posicoes) {
            if (!pode_avaliar()) {
                break;
            }

            int removido = candidata[posicao];
            candidata.erase(candidata.begin() + posicao);

            if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                return true;
            }
            candidata.insert(candidata.begin() + posicao, removido);
        }
        return false;
    }

    std::vector<int> vertices_disponiveis = vertices_fora_da_solucao(
        grafo.getOrder(), atual.fontes, gerador);

    if (tipo == TipoVizinhanca::substituicao) {
        for (int posicao : posicoes) {
            for (int vertice : vertices_disponiveis) {
                if (!pode_avaliar()) {
                    return false;
                }

                int anterior = candidata[posicao];
                candidata[posicao] = vertice;

                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }
                candidata[posicao] = anterior;
            }
        }
        return false;
    }

    if (tipo == TipoVizinhanca::realocacao) {
        std::vector<int> destinos =
            criar_ordem_aleatoria(quantidade_fontes, gerador);

        for (int origem : posicoes) {
            for (int destino : destinos) {
                if (origem == destino) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                if (origem < destino) {
                    std::rotate(
                        candidata.begin() + origem,
                        candidata.begin() + origem + 1,
                        candidata.begin() + destino + 1);
                } else {
                    std::rotate(
                        candidata.begin() + destino,
                        candidata.begin() + origem,
                        candidata.begin() + origem + 1);
                }

                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }

                if (origem < destino) {
                    std::rotate(
                        candidata.begin() + origem,
                        candidata.begin() + destino,
                        candidata.begin() + destino + 1);
                } else {
                    std::rotate(
                        candidata.begin() + destino,
                        candidata.begin() + destino + 1,
                        candidata.begin() + origem + 1);
                }
            }
        }
        return false;
    }

    if (tipo == TipoVizinhanca::troca) {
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

    if (tipo == TipoVizinhanca::reversao) {
        for (int primeira : posicoes) {
            for (int segunda : posicoes) {
                // Inverter dois elementos seria igual a vizinhanca de troca.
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

    if (tipo == TipoVizinhanca::realocacao_de_bloco) {
        if (quantidade_fontes < 3) {
            return false;
        }

        std::vector<int> inicios_de_bloco =
            criar_ordem_aleatoria(quantidade_fontes - 1, gerador);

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

    if (tipo == TipoVizinhanca::troca_de_blocos) {
        if (quantidade_fontes < 4) {
            return false;
        }

        std::vector<int> inicios_de_bloco =
            criar_ordem_aleatoria(quantidade_fontes - 1, gerador);

        for (int primeiro : inicios_de_bloco) {
            for (int segundo : inicios_de_bloco) {
                if (primeiro >= segundo || segundo - primeiro < 2) {
                    continue;
                }
                if (!pode_avaliar()) {
                    return false;
                }

                std::swap(candidata[primeiro], candidata[segundo]);
                std::swap(
                    candidata[primeiro + 1],
                    candidata[segundo + 1]);

                if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                    return true;
                }

                std::swap(candidata[primeiro], candidata[segundo]);
                std::swap(
                    candidata[primeiro + 1],
                    candidata[segundo + 1]);
            }
        }
        return false;
    }

    std::vector<int> destinos =
        criar_ordem_aleatoria(quantidade_fontes + 1, gerador);

    for (int vertice : vertices_disponiveis) {
        for (int destino : destinos) {
            if (!pode_avaliar()) {
                return false;
            }

            candidata.insert(candidata.begin() + destino, vertice);

            if (avaliar_e_aceitar(atual, candidata, avaliacoes)) {
                return true;
            }
            candidata.erase(candidata.begin() + destino);
        }
    }

    return false;
}

bool Vizinhancas::aplicar_movimento_aleatorio(
    std::vector<int>& fontes,
    std::mt19937& gerador,
    TipoVizinhanca& tipo_aplicado) const {

    std::vector<int> disponiveis = vertices_fora_da_solucao(
        grafo.getOrder(), fontes, gerador);

    for (int tentativa = 0; tentativa < 15; tentativa++) {
        std::uniform_int_distribution<int> escolher_tipo(0, 4);
        int tipo = escolher_tipo(gerador);

        if (tipo == 0 && fontes.size() > 1) {
            std::uniform_int_distribution<std::size_t> escolher(
                0, fontes.size() - 1);
            fontes.erase(fontes.begin() + escolher(gerador));
            tipo_aplicado = TipoVizinhanca::remocao;
            return true;
        }

        if (tipo == 1 && !fontes.empty() && !disponiveis.empty()) {
            std::uniform_int_distribution<std::size_t> escolher_fonte(
                0, fontes.size() - 1);
            std::uniform_int_distribution<std::size_t> escolher_vertice(
                0, disponiveis.size() - 1);
            fontes[escolher_fonte(gerador)] =
                disponiveis[escolher_vertice(gerador)];
            tipo_aplicado = TipoVizinhanca::substituicao;
            return true;
        }

        if (tipo == 2 && fontes.size() > 1) {
            std::uniform_int_distribution<std::size_t> escolher(
                0, fontes.size() - 1);
            std::size_t origem = escolher(gerador);
            std::size_t destino = escolher(gerador);

            if (origem != destino) {
                int vertice = fontes[origem];
                fontes.erase(fontes.begin() + origem);
                fontes.insert(fontes.begin() + destino, vertice);
                tipo_aplicado = TipoVizinhanca::realocacao;
                return true;
            }
        }

        if (tipo == 3 && fontes.size() > 1) {
            std::uniform_int_distribution<std::size_t> escolher(
                0, fontes.size() - 1);
            std::size_t primeira = escolher(gerador);
            std::size_t segunda = escolher(gerador);

            if (primeira != segunda) {
                std::swap(fontes[primeira], fontes[segunda]);
                tipo_aplicado = TipoVizinhanca::troca;
                return true;
            }
        }

        if (tipo == 4 && !disponiveis.empty()) {
            std::uniform_int_distribution<std::size_t> escolher_vertice(
                0, disponiveis.size() - 1);
            std::uniform_int_distribution<std::size_t> escolher_posicao(
                0, fontes.size());
            fontes.insert(
                fontes.begin() + escolher_posicao(gerador),
                disponiveis[escolher_vertice(gerador)]);
            tipo_aplicado = TipoVizinhanca::adicao;
            return true;
        }
    }

    return false;
}

ResultadoPerturbacao Vizinhancas::perturbar(
    const Solucao& atual,
    unsigned intensidade,
    std::mt19937& gerador,
    unsigned limite_de_avaliacoes,
    const std::chrono::steady_clock::time_point& limite_de_tempo) const {

    ResultadoPerturbacao resultado;
    resultado.solucao = atual;
    std::vector<int> fontes;
    fontes.reserve(grafo.getOrder());

    // Cada passo da perturbacao parte da ultima sequencia ainda completa.
    // Uma tentativa incompleta e descartada, nao reparada.
    for (unsigned movimento = 0; movimento < intensidade; movimento++) {
        bool encontrou_movimento_valido = false;

        for (int tentativa = 0;
             tentativa < 20 &&
             resultado.avaliacoes < limite_de_avaliacoes &&
             !tempo_esgotado(limite_de_tempo);
             tentativa++) {

            fontes.assign(
                resultado.solucao.fontes.begin(),
                resultado.solucao.fontes.end());

            TipoVizinhanca tipo = TipoVizinhanca::troca;
            if (!aplicar_movimento_aleatorio(fontes, gerador, tipo)) {
                continue;
            }

            AvaliacaoSolucao avaliacao = avaliador.avaliar_valor(fontes);
            resultado.avaliacoes++;

            if (!avaliacao.completa) {
                resultado.tentativas_invalidas++;
                continue;
            }

            Solucao nova = avaliador.avaliar(fontes);
            if (nova.fontes == resultado.solucao.fontes) {
                continue;
            }

            resultado.solucao = std::move(nova);
            resultado.movimentos[indice_da_vizinhanca(tipo)]++;
            encontrou_movimento_valido = true;
            break;
        }

        if (!encontrou_movimento_valido) {
            break;
        }
    }

    return resultado;
}
