#include "Avaliador.h"
#include "SimulacaoQueima.h"

#include <cstddef>
#include <stdexcept>

namespace {

struct MemoriaDaAvaliacao {
    EstadoQueima estado;
};

// O GVNS executa muitas simulacoes seguidas. Esta memoria e reaproveitada
// para nao alocar novamente os vetores do estado em cada vizinho testado.
thread_local MemoriaDaAvaliacao memoria;

AvaliacaoSolucao simular(
    const Graph& grafo,
    const std::vector<int>& fontes,
    std::vector<int>* fontes_usadas) {

    EstadoQueima& estado = memoria.estado;
    estado.reiniciar(grafo.getOrder());

    if (fontes_usadas != nullptr) {
        fontes_usadas->clear();
        fontes_usadas->reserve(fontes.size());
    }

    AvaliacaoSolucao avaliacao;
    std::size_t proxima_fonte = 0;
    bool processo_continua = !estado.todos_queimados();

    while (processo_continua) {
        avaliacao.rodadas++;
        bool algum_vertice_queimou = false;

        for (int vertice : estado.fila_propagacao_atual) {
            if (queimar_vertice(grafo, vertice, estado)) {
                algum_vertice_queimou = true;
                avaliacao.soma_das_rodadas_de_queima += avaliacao.rodadas;
            }
        }
        estado.fila_propagacao_atual.clear();

        if (estado.todos_queimados()) {
            break;
        }

        while (proxima_fonte < fontes.size()) {
            int vertice = fontes[proxima_fonte];
            proxima_fonte++;

            if (vertice < 0 ||
                vertice >= static_cast<int>(grafo.getOrder())) {
                throw std::invalid_argument(
                    "A sequencia possui um vertice invalido");
            }

            if (estado.queimado[vertice]) {
                continue;
            }

            queimar_vertice(grafo, vertice, estado);
            if (fontes_usadas != nullptr) {
                fontes_usadas->push_back(vertice);
            }
            avaliacao.fontes_usadas++;
            avaliacao.soma_das_rodadas_de_queima += avaliacao.rodadas;
            algum_vertice_queimou = true;
            break;
        }

        if (estado.todos_queimados()) {
            break;
        }

        terminar_rodada(estado);

        processo_continua = algum_vertice_queimou ||
            !estado.fila_propagacao_atual.empty();
    }

    avaliacao.completa = estado.todos_queimados();
    avaliacao.vertices_queimados = estado.total_queimados;
    return avaliacao;
}

}  // namespace

Avaliador::Avaliador(const Graph& grafo_recebido)
    : grafo(grafo_recebido) {
}

AvaliacaoSolucao Avaliador::avaliar_valor(
    const std::vector<int>& fontes) const {
    return simular(grafo, fontes, nullptr);
}

Solucao Avaliador::avaliar(const std::vector<int>& fontes) const {
    Solucao solucao;
    solucao.avaliacao = simular(grafo, fontes, &solucao.fontes);
    return solucao;
}

bool Avaliador::melhor_que(
    const AvaliacaoSolucao& candidata,
    const AvaliacaoSolucao& referencia) const {

    if (candidata.completa != referencia.completa) {
        return candidata.completa;
    }

    if (!candidata.completa) {
        if (candidata.vertices_queimados != referencia.vertices_queimados) {
            return candidata.vertices_queimados > referencia.vertices_queimados;
        }
        return false;
    }

    if (candidata.rodadas != referencia.rodadas) {
        return candidata.rodadas < referencia.rodadas;
    }

    if (candidata.soma_das_rodadas_de_queima !=
        referencia.soma_das_rodadas_de_queima) {
        return candidata.soma_das_rodadas_de_queima <
            referencia.soma_das_rodadas_de_queima;
    }

    if (candidata.fontes_usadas != referencia.fontes_usadas) {
        return candidata.fontes_usadas < referencia.fontes_usadas;
    }

    return false;
}

bool Avaliador::melhor_que(
    const Solucao& candidata,
    const Solucao& referencia) const {
    return melhor_que(candidata.avaliacao, referencia.avaliacao);
}
