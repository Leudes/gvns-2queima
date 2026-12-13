#include "GVNS.h"
#include "Graph.h"
#include "SaidaExperimento.h"

#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

struct ParametrosDoPrograma {
    std::string caminho_do_grafo;
    std::string arquivo_de_saida = "resultados_gvns.csv";
    std::string arquivo_de_convergencia;
    ParametrosGVNS gvns;
    unsigned tentativas = 1;
    unsigned long semente = 0;
    bool modo_irace = false;
};

struct ResultadoDoPrograma {
    std::string nome_do_grafo;
    std::size_t numero_de_vertices = 0;
    std::size_t numero_de_arestas = 0;
    float densidade = 0.0f;
    std::string algoritmo;
    unsigned tentativa = 0;
    unsigned long semente = 0;
    double tempo_limite_segundos = 0.0;
    ResultadoGVNS gvns;
};

ParametrosDoPrograma ler_argumentos(int argc, char* argv[]);
void criar_cabecalho_se_necessario(const std::string& nome_do_arquivo);
void salvar_resultado(
    const std::string& nome_do_arquivo,
    const ResultadoDoPrograma& resultado);
void mostrar_ajuda(const char* nome_do_programa);
std::string nome_do_algoritmo(ConjuntoVizinhancas conjunto);

int main(int argc, char* argv[]) {
    try {
        ParametrosDoPrograma parametros = ler_argumentos(argc, argv);

        if (!parametros.modo_irace) {
            criar_cabecalho_se_necessario(parametros.arquivo_de_saida);
            if (!parametros.arquivo_de_convergencia.empty()) {
                garantir_cabecalho_csv(
                    parametros.arquivo_de_convergencia,
                    cabecalho_convergencia_gvns());
            }
        }

        Graph grafo(parametros.caminho_do_grafo);
        BuscaGVNS gvns(grafo);

        for (unsigned tentativa = 0;
             tentativa < parametros.tentativas;
             tentativa++) {

            unsigned long semente = parametros.semente + tentativa;
            ResultadoGVNS resultado_gvns = gvns.executar(
                parametros.gvns,
                semente);

            if (parametros.modo_irace) {
                std::cout
                    << resultado_gvns.melhor_solucao.avaliacao.rodadas
                    << '\n';
                continue;
            }

            ResultadoDoPrograma resultado;
            resultado.nome_do_grafo = std::filesystem::path(
                parametros.caminho_do_grafo).filename().string();
            resultado.numero_de_vertices = grafo.getOrder();
            resultado.numero_de_arestas = grafo.getSize();
            resultado.densidade = grafo.getDensity();
            resultado.algoritmo = nome_do_algoritmo(
                parametros.gvns.conjunto_vizinhancas);
            resultado.tentativa = tentativa + 1;
            resultado.semente = semente;
            resultado.tempo_limite_segundos =
                parametros.gvns.tempo_limite_segundos;
            resultado.gvns = std::move(resultado_gvns);

            salvar_resultado(parametros.arquivo_de_saida, resultado);
            salvar_convergencia_gvns(
                parametros.arquivo_de_convergencia,
                resultado.algoritmo,
                resultado.nome_do_grafo,
                resultado.tentativa,
                resultado.semente,
                resultado.gvns.convergencia);
        }
    } catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }

    return 0;
}

ParametrosDoPrograma ler_argumentos(int argc, char* argv[]) {
    if (argc < 2) {
        mostrar_ajuda(argv[0]);
        throw std::invalid_argument("informe o arquivo do grafo");
    }

    ParametrosDoPrograma parametros;
    parametros.caminho_do_grafo = argv[1];

    for (int posicao = 2; posicao < argc; posicao++) {
        std::string argumento = argv[posicao];

        auto proximo_valor = [&]() -> std::string {
            if (posicao + 1 >= argc) {
                throw std::invalid_argument(
                    "falta o valor de " + argumento);
            }
            posicao++;
            return argv[posicao];
        };

        if (argumento == "--tempo") {
            parametros.gvns.tempo_limite_segundos =
                std::stod(proximo_valor());
        } else if (argumento == "--kmax") {
            parametros.gvns.maior_intensidade =
                std::stoul(proximo_valor());
        } else if (argumento == "--sem-melhoria") {
            parametros.gvns.limite_sem_melhoria =
                std::stoul(proximo_valor());
        } else if (argumento == "--avaliacoes-vizinhanca") {
            parametros.gvns.avaliacoes_por_vizinhanca =
                std::stoul(proximo_valor());
        } else if (argumento == "--avaliacoes-vnd") {
            parametros.gvns.avaliacoes_por_vnd =
                std::stoul(proximo_valor());
        } else if (argumento == "--avaliacoes-vnd-inicial") {
            parametros.gvns.avaliacoes_vnd_inicial =
                std::stoul(proximo_valor());
        } else if (argumento == "--limite-avaliacoes") {
            parametros.gvns.limite_avaliacoes_total =
                std::stoul(proximo_valor());
        } else if (argumento == "--fracao-vnd-inicial") {
            parametros.gvns.fracao_tempo_vnd_inicial =
                std::stod(proximo_valor());
        } else if (argumento == "--vizinhancas-ampliadas") {
            parametros.gvns.conjunto_vizinhancas =
                ConjuntoVizinhancas::ampliadas;
        } else if (argumento == "--com-reversao") {
            parametros.gvns.conjunto_vizinhancas =
                ConjuntoVizinhancas::com_reversao;
        } else if (argumento == "--trials") {
            parametros.tentativas = std::stoul(proximo_valor());
        } else if (argumento == "--seed") {
            parametros.semente = std::stoul(proximo_valor());
        } else if (argumento == "--output") {
            parametros.arquivo_de_saida = proximo_valor();
        } else if (argumento == "--convergence" ||
                   argumento == "--convergencia") {
            parametros.arquivo_de_convergencia = proximo_valor();
        } else if (argumento == "--irace") {
            parametros.modo_irace = true;
        } else if (argumento == "--help" || argumento == "-h") {
            mostrar_ajuda(argv[0]);
            std::exit(0);
        } else {
            throw std::invalid_argument(
                "argumento desconhecido: " + argumento);
        }
    }

    if (parametros.tentativas == 0) {
        throw std::invalid_argument("--trials deve ser maior que zero");
    }

    if (parametros.modo_irace && parametros.tentativas != 1) {
        throw std::invalid_argument(
            "o modo --irace exige --trials 1");
    }

    return parametros;
}

void mostrar_ajuda(const char* nome_do_programa) {
    std::cerr
        << "Uso: " << nome_do_programa << " <grafo> [opcoes]\n"
        << "Opcoes:\n"
        << "  --tempo SEGUNDOS\n"
        << "  --kmax VALOR\n"
        << "  --sem-melhoria VALOR\n"
        << "  --avaliacoes-vizinhanca VALOR\n"
        << "  --avaliacoes-vnd VALOR\n"
        << "  --avaliacoes-vnd-inicial VALOR\n"
        << "  --limite-avaliacoes VALOR (0 desativa)\n"
        << "  --fracao-vnd-inicial VALOR (maior que 0 e ate 1)\n"
        << "  --com-reversao\n"
        << "  --vizinhancas-ampliadas\n"
        << "  --trials VALOR\n"
        << "  --seed VALOR\n"
        << "  --output ARQUIVO\n"
        << "  --convergence ARQUIVO\n"
        << "  --irace\n";
}

std::string nome_do_algoritmo(ConjuntoVizinhancas conjunto) {
    if (conjunto == ConjuntoVizinhancas::com_reversao) {
        return "gvns_sources_reversal_quatro_construcoes";
    }
    if (conjunto == ConjuntoVizinhancas::ampliadas) {
        return "gvns_sources_extended_quatro_construcoes";
    }
    return "gvns_sources_basic_quatro_construcoes";
}

void criar_cabecalho_se_necessario(const std::string& nome_do_arquivo) {
    std::ostringstream cabecalho;
    cabecalho
        << "graph_name,graph_order,graph_size,density,fitness_value,"
        << "elapsed_time(microsecond),fontes_usadas,iteracoes,avaliacoes,"
        << "melhorias_gvns,melhorias_busca_local,heuristica_inicial,seed,"
        << "rodadas_inicial,rodadas_apos_vnd_inicial,"
        << "perturbacoes_invalidas,motivo_parada,"
        << "tempo_ate_melhor(microsecond)";

    const TipoVizinhanca tipos[quantidade_de_vizinhancas] = {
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
        cabecalho << ",vnd_" << nome_da_vizinhanca(tipo) << "_chamadas"
                << ",vnd_" << nome_da_vizinhanca(tipo) << "_avaliacoes"
                << ",vnd_" << nome_da_vizinhanca(tipo) << "_melhorias"
                << ",vnd_" << nome_da_vizinhanca(tipo)
                << "_tempo(microsecond)";
    }

    for (TipoVizinhanca tipo : tipos) {
        cabecalho << ",perturbacao_" << nome_da_vizinhanca(tipo)
                << "_movimentos";
    }
    cabecalho
        << ",algorithm,trial,elapsed_time_seconds,time_to_best_seconds,"
        << "time_limit_seconds,budget_fraction_to_best,sequence";
    garantir_cabecalho_csv(nome_do_arquivo, cabecalho.str());
}

void salvar_resultado(
    const std::string& nome_do_arquivo,
    const ResultadoDoPrograma& resultado) {

    std::ofstream arquivo(nome_do_arquivo, std::ios::app);
    if (!arquivo) {
        throw std::runtime_error(
            "nao foi possivel abrir " + nome_do_arquivo);
    }

    const ResultadoGVNS& gvns = resultado.gvns;
    const Solucao& melhor = gvns.melhor_solucao;
    long long microssegundos = static_cast<long long>(
        gvns.tempo_segundos * 1000000.0);
    long long microssegundos_ate_melhor = static_cast<long long>(
        gvns.tempo_ate_melhor_segundos * 1000000.0);

    arquivo
        << resultado.nome_do_grafo << ','
        << resultado.numero_de_vertices << ','
        << resultado.numero_de_arestas << ','
        << resultado.densidade << ','
        << melhor.avaliacao.rodadas << ','
        << microssegundos << ','
        << melhor.avaliacao.fontes_usadas << ','
        << gvns.iteracoes << ','
        << gvns.avaliacoes << ','
        << gvns.melhorias_do_gvns << ','
        << gvns.melhorias_da_busca_local << ','
        << gvns.heuristica_inicial << ','
        << resultado.semente << ','
        << gvns.rodadas_solucao_inicial << ','
        << gvns.rodadas_apos_vnd_inicial << ','
        << gvns.perturbacoes_invalidas << ','
        << gvns.motivo_da_parada << ','
        << microssegundos_ate_melhor;

    for (const EstatisticaVizinhanca& estatistica :
         gvns.estatisticas_das_vizinhancas) {
        long long tempo = static_cast<long long>(
            estatistica.tempo_segundos * 1000000.0);
        arquivo << ',' << estatistica.chamadas
                << ',' << estatistica.avaliacoes
                << ',' << estatistica.melhorias
                << ',' << tempo;
    }

    for (unsigned movimentos : gvns.movimentos_de_perturbacao) {
        arquivo << ',' << movimentos;
    }
    arquivo << ',' << resultado.algoritmo
            << ',' << resultado.tentativa
            << ',' << gvns.tempo_segundos
            << ',' << gvns.tempo_ate_melhor_segundos
            << ',' << resultado.tempo_limite_segundos
            << ',' << gvns.tempo_ate_melhor_segundos /
                           resultado.tempo_limite_segundos
            << ',';
    salvar_vetor_na_celula_csv(arquivo, melhor.fontes);
    arquivo << '\n';
}
