#!/usr/bin/env python3

import argparse
import csv
import statistics
import subprocess
import tempfile
from collections import defaultdict
from pathlib import Path

from comparar_com_brkga import (
    PASTA_GVNS,
    avaliar_sequencia,
    ler_csv,
    ler_grafo,
    ler_saida_gvns,
    localizar_instancia,
    salvar_configuracao,
)


BASE_ATUAL_PADRAO = (
    PASTA_GVNS
    / "tests/resultados/comparacao_brkga_pre_calibracao/resultados.csv"
)
EXECUTAVEL = PASTA_GVNS / "gvns-2queima"
VERSAO_BASE = "GVNS_fontes"

VIZINHANCAS = [
    "remocao",
    "substituicao",
    "realocacao",
    "troca",
    "reversao",
    "realocacao_bloco",
    "troca_blocos",
    "adicao",
]

CAMPOS_FIXOS = [
    "version",
    "instance",
    "vertices",
    "edges",
    "trial",
    "seed",
    "fitness",
    "elapsed_us",
    "direct_burns",
    "time_budget_s",
    "evaluations",
    "gvns_improvements",
    "local_search_improvements",
    "initial_fitness",
    "fitness_after_initial_vnd",
    "invalid_perturbations",
    "stop_reason",
    "time_to_best_us",
]

CAMPOS_VIZINHANCAS = []
for nome in VIZINHANCAS:
    CAMPOS_VIZINHANCAS.extend(
        [
            f"{nome}_calls",
            f"{nome}_evaluations",
            f"{nome}_improvements",
            f"{nome}_time_us",
        ]
    )

CAMPOS_BRUTOS = CAMPOS_FIXOS + CAMPOS_VIZINHANCAS


def ler_argumentos():
    parser = argparse.ArgumentParser(
        description=(
            "Compara o GVNS de fontes atual com uma variante que acrescenta "
            "novas vizinhancas."
        )
    )
    parser.add_argument("--repeticoes", type=int, default=10)
    parser.add_argument("--semente-inicial", type=int, default=0)
    parser.add_argument(
        "--variante",
        choices=["reversao", "ampliada"],
        default="reversao",
        help=(
            "reversao acrescenta somente reversao; ampliada acrescenta "
            "reversao e as duas vizinhancas de blocos"
        ),
    )
    parser.add_argument(
        "--base-atual",
        type=Path,
        default=BASE_ATUAL_PADRAO,
        help="CSV do benchmark anterior que contem GVNS_fontes",
    )
    parser.add_argument("--saida", type=Path)
    return parser.parse_args()


def executar_variante(
    instancia,
    repeticao,
    tempo,
    arquivo_temporario,
    versao,
    opcao,
):
    comando = [
        str(EXECUTAVEL),
        str(instancia),
        "--tempo",
        f"{tempo:.9f}",
        "--seed",
        str(repeticao),
        opcao,
        "--output",
        str(arquivo_temporario),
    ]
    subprocess.run(
        comando,
        cwd=PASTA_GVNS,
        check=True,
        timeout=max(30.0, tempo + 30.0),
    )

    adjacencias, numero_arestas = ler_grafo(instancia)
    resultado, sequencia = ler_saida_gvns(
        arquivo_temporario,
        versao,
        len(adjacencias),
    )
    fitness = int(float(resultado["fitness_value"]))
    fitness_conferido = avaliar_sequencia(adjacencias, sequencia)
    if fitness != fitness_conferido:
        raise ValueError(
            f"fitness invalido em {instancia.name}: "
            f"programa={fitness}, conferido={fitness_conferido}"
        )

    linha = {
        "version": versao,
        "instance": instancia.name,
        "vertices": len(adjacencias),
        "edges": numero_arestas,
        "trial": repeticao,
        "seed": repeticao,
        "fitness": fitness,
        "elapsed_us": int(resultado["elapsed_time(microsecond)"]),
        "direct_burns": len(sequencia),
        "time_budget_s": f"{tempo:.9f}",
        "evaluations": resultado["avaliacoes"],
        "gvns_improvements": resultado["melhorias_gvns"],
        "local_search_improvements": resultado["melhorias_busca_local"],
        "initial_fitness": resultado["rodadas_inicial"],
        "fitness_after_initial_vnd": resultado[
            "rodadas_apos_vnd_inicial"
        ],
        "invalid_perturbations": resultado["perturbacoes_invalidas"],
        "stop_reason": resultado["motivo_parada"],
        "time_to_best_us": resultado["tempo_ate_melhor(microsecond)"],
    }

    for nome in VIZINHANCAS:
        linha[f"{nome}_calls"] = resultado[f"vnd_{nome}_chamadas"]
        linha[f"{nome}_evaluations"] = resultado[
            f"vnd_{nome}_avaliacoes"
        ]
        linha[f"{nome}_improvements"] = resultado[
            f"vnd_{nome}_melhorias"
        ]
        linha[f"{nome}_time_us"] = resultado[
            f"vnd_{nome}_tempo(microsecond)"
        ]

    return linha


def preparar_base(caminho, repeticoes):
    linhas = [
        linha
        for linha in ler_csv(caminho)
        if linha["version"] == VERSAO_BASE
        and int(linha["trial"]) in repeticoes
    ]
    por_chave = {
        (linha["instance"], int(linha["trial"])): linha
        for linha in linhas
    }
    instancias = list(dict.fromkeys(linha["instance"] for linha in linhas))

    faltantes = [
        (instancia, repeticao)
        for instancia in instancias
        for repeticao in sorted(repeticoes)
        if (instancia, repeticao) not in por_chave
    ]
    if not instancias or faltantes:
        raise ValueError(
            "a base anterior nao possui todas as execucoes solicitadas"
        )

    orcamentos = {}
    for instancia in instancias:
        valores = {
            float(por_chave[(instancia, repeticao)]["time_budget_s"])
            for repeticao in repeticoes
        }
        if len(valores) != 1:
            raise ValueError(
                f"tempos de referencia diferentes para {instancia}"
            )
        orcamentos[instancia] = valores.pop()

    return linhas, instancias, orcamentos


def resumir(
    linhas_base,
    linhas_variante,
    repeticoes,
    pasta_saida,
    versao_variante,
):
    todas = []
    for versao, linhas in (
        (VERSAO_BASE, linhas_base),
        (versao_variante, linhas_variante),
    ):
        for linha in linhas:
            todas.append(
                {
                    "version": versao,
                    "instance": linha["instance"],
                    "trial": int(linha["trial"]),
                    "fitness": int(float(linha["fitness"])),
                    "elapsed_us": float(linha["elapsed_us"]),
                }
            )

    agrupado = defaultdict(list)
    for linha in todas:
        agrupado[(linha["version"], linha["instance"])].append(linha)

    campos = [
        "version",
        "instance",
        "runs",
        "mean_fitness",
        "best_fitness",
        "stdev_fitness",
        "mean_time_ms",
    ]
    with (pasta_saida / "resumo_por_instancia.csv").open(
        "w", newline="", encoding="utf-8"
    ) as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=campos)
        escritor.writeheader()
        for (versao, instancia), linhas in sorted(agrupado.items()):
            fitness = [linha["fitness"] for linha in linhas]
            escritor.writerow(
                {
                    "version": versao,
                    "instance": instancia,
                    "runs": len(linhas),
                    "mean_fitness": f"{statistics.mean(fitness):.6f}",
                    "best_fitness": min(fitness),
                    "stdev_fitness": f"{statistics.pstdev(fitness):.6f}",
                    "mean_time_ms": (
                        f"{statistics.mean(l['elapsed_us'] for l in linhas) / 1000.0:.6f}"
                    ),
                }
            )

    por_chave = {
        (linha["version"], linha["instance"], linha["trial"]): linha
        for linha in todas
    }
    instancias = sorted({linha["instance"] for linha in todas})
    vitorias = empates = derrotas = 0
    linhas_pareadas = []
    for instancia in instancias:
        w = t = l = 0
        for repeticao in sorted(repeticoes):
            base = por_chave[(VERSAO_BASE, instancia, repeticao)]["fitness"]
            ampliada = por_chave[
                (versao_variante, instancia, repeticao)
            ]["fitness"]
            if ampliada < base:
                w += 1
            elif ampliada == base:
                t += 1
            else:
                l += 1
        vitorias += w
        empates += t
        derrotas += l
        linhas_pareadas.append(
            {
                "instance": instancia,
                "expanded_wins": w,
                "ties": t,
                "expanded_losses": l,
            }
        )

    with (pasta_saida / "comparacao_pareada.csv").open(
        "w", newline="", encoding="utf-8"
    ) as arquivo:
        escritor = csv.DictWriter(
            arquivo,
            fieldnames=[
                "instance",
                "expanded_wins",
                "ties",
                "expanded_losses",
            ],
        )
        escritor.writeheader()
        escritor.writerows(linhas_pareadas)
        escritor.writerow(
            {
                "instance": "TOTAL",
                "expanded_wins": vitorias,
                "ties": empates,
                "expanded_losses": derrotas,
            }
        )

    contribuicoes = []
    for nome in VIZINHANCAS:
        chamadas = sum(int(linha[f"{nome}_calls"]) for linha in linhas_variante)
        avaliacoes = sum(
            int(linha[f"{nome}_evaluations"])
            for linha in linhas_variante
        )
        melhorias = sum(
            int(linha[f"{nome}_improvements"])
            for linha in linhas_variante
        )
        tempo_us = sum(
            int(linha[f"{nome}_time_us"])
            for linha in linhas_variante
        )
        contribuicoes.append(
            {
                "neighborhood": nome,
                "calls": chamadas,
                "evaluations": avaliacoes,
                "improvements": melhorias,
                "improvements_per_1000_evaluations": (
                    f"{1000.0 * melhorias / avaliacoes:.6f}"
                    if avaliacoes
                    else "0.000000"
                ),
                "time_ms": f"{tempo_us / 1000.0:.6f}",
            }
        )

    with (pasta_saida / "contribuicao_vizinhancas.csv").open(
        "w", newline="", encoding="utf-8"
    ) as arquivo:
        escritor = csv.DictWriter(
            arquivo, fieldnames=list(contribuicoes[0].keys())
        )
        escritor.writeheader()
        escritor.writerows(contribuicoes)

    for versao in (VERSAO_BASE, versao_variante):
        linhas = [linha for linha in todas if linha["version"] == versao]
        print(
            f"{versao:24} "
            f"media={statistics.mean(l['fitness'] for l in linhas):.3f} "
            f"tempo_medio={statistics.mean(l['elapsed_us'] for l in linhas) / 1e6:.3f}s"
        )
    print(
        f"Variante x atual: {vitorias} vitorias, "
        f"{empates} empates, {derrotas} derrotas"
    )


def main():
    args = ler_argumentos()
    if args.repeticoes <= 0:
        raise ValueError("--repeticoes deve ser maior que zero")
    if args.semente_inicial < 0:
        raise ValueError("--semente-inicial nao pode ser negativa")
    if not EXECUTAVEL.is_file():
        raise FileNotFoundError("execute make antes do benchmark")

    caminho_base = args.base_atual.resolve()
    if args.variante == "reversao":
        versao_variante = "GVNS_fontes_reversao"
        opcao = "--com-reversao"
        saida_padrao = (
            PASTA_GVNS
            / "benchmark/results/comparacao_reversao_fontes"
        )
        novas_vizinhancas = "reversao"
    else:
        versao_variante = "GVNS_fontes_ampliado"
        opcao = "--vizinhancas-ampliadas"
        saida_padrao = (
            PASTA_GVNS
            / "benchmark/results/comparacao_vizinhancas_fontes"
        )
        novas_vizinhancas = (
            "reversao,realocacao_bloco,troca_blocos"
        )
    pasta_saida = (args.saida or saida_padrao).resolve()
    repeticoes = set(
        range(args.semente_inicial, args.semente_inicial + args.repeticoes)
    )
    linhas_base, instancias, orcamentos = preparar_base(
        caminho_base, repeticoes
    )
    caminhos = {nome: localizar_instancia(nome) for nome in instancias}

    pasta_saida.mkdir(parents=True, exist_ok=True)
    configuracao = {
        "repeticoes": str(args.repeticoes),
        "semente_inicial": str(args.semente_inicial),
        "base_atual": str(caminho_base),
        "variante": args.variante,
        "novas_vizinhancas": novas_vizinhancas,
    }
    for instancia in instancias:
        configuracao[f"tempo_{instancia}"] = f"{orcamentos[instancia]:.9f}"
    salvar_configuracao(pasta_saida / "configuracao.csv", configuracao)

    nome_resultados = (
        "resultados_reversao.csv"
        if args.variante == "reversao"
        else "resultados_ampliado.csv"
    )
    caminho_bruto = pasta_saida / nome_resultados
    concluidos = set()
    if caminho_bruto.exists():
        concluidos = {
            (linha["instance"], int(linha["trial"]))
            for linha in ler_csv(caminho_bruto)
        }

    total = len(instancias) * len(repeticoes)
    print(f"Execucoes totais: {total}; pendentes: {total - len(concluidos)}")
    print(
        "Tempo maximo estimado: "
        f"{sum(orcamentos.values()) * len(repeticoes) / 60.0:.1f} minutos"
    )

    arquivo_novo = not caminho_bruto.exists()
    with caminho_bruto.open("a", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=CAMPOS_BRUTOS)
        if arquivo_novo:
            escritor.writeheader()
            arquivo.flush()

        executadas = len(concluidos)
        for instancia in instancias:
            for repeticao in sorted(repeticoes):
                chave = (instancia, repeticao)
                if chave in concluidos:
                    continue

                with tempfile.TemporaryDirectory() as temporaria:
                    saida_temporaria = Path(temporaria) / "resultado.csv"
                    linha = executar_variante(
                        caminhos[instancia],
                        repeticao,
                        orcamentos[instancia],
                        saida_temporaria,
                        versao_variante,
                        opcao,
                    )
                escritor.writerow(linha)
                arquivo.flush()
                executadas += 1
                print(
                    f"[{executadas}/{total}] {instancia} "
                    f"semente={repeticao} fitness={linha['fitness']}"
                )

    linhas_variante = ler_csv(caminho_bruto)
    resumir(
        linhas_base,
        linhas_variante,
        repeticoes,
        pasta_saida,
        versao_variante,
    )
    print(f"Resultados salvos em: {pasta_saida}")


if __name__ == "__main__":
    main()
