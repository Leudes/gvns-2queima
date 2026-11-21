#ifndef SAIDA_EXPERIMENTO_H
#define SAIDA_EXPERIMENTO_H

#include "GVNS.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <string>
#include <vector>

inline void garantir_cabecalho_csv(
    const std::string& nome_do_arquivo,
    const std::string& cabecalho) {

    if (std::filesystem::exists(nome_do_arquivo)) {
        std::ifstream leitura(nome_do_arquivo);
        std::string cabecalho_existente;
        std::getline(leitura, cabecalho_existente);
        if (cabecalho_existente.empty()) {
            std::ofstream arquivo(nome_do_arquivo);
            arquivo << cabecalho << '\n';
            return;
        }
        if (cabecalho_existente != cabecalho) {
            throw std::runtime_error(
                "o arquivo " + nome_do_arquivo +
                " usa um formato antigo; escolha outro nome ou mova o arquivo");
        }
        return;
    }

    std::ofstream arquivo(nome_do_arquivo);
    if (!arquivo) {
        throw std::runtime_error(
            "nao foi possivel criar " + nome_do_arquivo);
    }
    arquivo << cabecalho << '\n';
}

inline const std::string& cabecalho_convergencia_gvns() {
    static const std::string cabecalho =
        "algorithm,graph_name,trial,seed,time_seconds,progress_type,"
        "progress,evaluations,best_value,event";
    return cabecalho;
}

inline void salvar_convergencia_gvns(
    const std::string& nome_do_arquivo,
    const std::string& algoritmo,
    const std::string& grafo,
    unsigned tentativa,
    unsigned long semente,
    const std::vector<PontoConvergenciaGVNS>& pontos) {

    if (nome_do_arquivo.empty()) {
        return;
    }
    std::ofstream arquivo(nome_do_arquivo, std::ios::app);
    if (!arquivo) {
        throw std::runtime_error(
            "nao foi possivel abrir " + nome_do_arquivo);
    }

    arquivo << std::setprecision(12);
    for (const PontoConvergenciaGVNS& ponto : pontos) {
        arquivo << algoritmo << ','
                << grafo << ','
                << tentativa << ','
                << semente << ','
                << ponto.tempo_segundos << ','
                << "iteration," << ponto.iteracoes << ','
                << ponto.avaliacoes << ','
                << ponto.melhor_valor << ','
                << ponto.evento << '\n';
    }
}

template <class Tipo>
void salvar_vetor_na_celula_csv(
    std::ofstream& arquivo,
    const std::vector<Tipo>& valores) {

    arquivo << '"';
    for (std::size_t posicao = 0; posicao < valores.size(); posicao++) {
        if (posicao > 0) {
            arquivo << ' ';
        }
        arquivo << valores[posicao];
    }
    arquivo << '"';
}

#endif
