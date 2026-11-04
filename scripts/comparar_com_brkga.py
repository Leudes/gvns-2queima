#!/usr/bin/env python3

import argparse
import csv
import statistics
import subprocess
import tempfile
from collections import defaultdict
from pathlib import Path


PASTA_GVNS = Path(__file__).resolve().parents[1]
PASTA_BRKGA = PASTA_GVNS.parent / "BRKGA"
RESULTADOS_BRKGA_PADRAO = (
    PASTA_BRKGA
    / "tests/resultados/decoders_calibrados_base01/resultados.csv"
)
SAIDA_PADRAO = (
    PASTA_GVNS
    / "benchmark/results/comparacao_brkga_pre_calibracao"
)

VERSOES_GVNS = {
    "GVNS_fontes": PASTA_GVNS / "gvns-2queima",
    "GVNS_permutacao": PASTA_GVNS / "gvns-permutacao",
}

CAMPOS_BRUTOS = [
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
    "stop_reason",
]


def ler_argumentos():
    parser = argparse.ArgumentParser(
        description=(
            "Executa apenas os dois GVNS e compara com os resultados "
            "calibrados do BRKGA que ja estao salvos."
        )
    )
    parser.add_argument(
        "--repeticoes",
        type=int,
        default=10,
        help="quantidade de sementes consecutivas (padrao: 10)",
    )
    parser.add_argument(
        "--semente-inicial",
        type=int,
        default=0,
        help="primeira semente e repeticao do BRKGA (padrao: 0)",
    )
    grupo_tempo = parser.add_mutually_exclusive_group()
    grupo_tempo.add_argument(
        "--tempo",
        type=float,
        help="tempo fixo em segundos para cada execucao de cada GVNS",
    )
    grupo_tempo.add_argument(
        "--referencia-tempo",
        help=(
            "versao do BRKGA usada para calcular o tempo por instancia; "
            "use media_brkga para a media das seis versoes"
        ),
    )
    parser.add_argument(
        "--resultados-brkga",
        type=Path,
        default=RESULTADOS_BRKGA_PADRAO,
    )
    parser.add_argument(
        "--saida",
        type=Path,
        default=SAIDA_PADRAO,
    )
    return parser.parse_args()


def ler_csv(caminho):
    with caminho.open(newline="", encoding="utf-8") as arquivo:
        return list(csv.DictReader(arquivo))


def localizar_instancia(nome):
    pastas = [
        PASTA_BRKGA / "graph_dataset/splits/final",
        PASTA_BRKGA / "graph_dataset/splits/irace",
        PASTA_BRKGA / "graph_dataset/generated",
        PASTA_BRKGA / "graph_dataset/clean",
    ]
    for pasta in pastas:
        candidato = pasta / nome
        if candidato.is_file():
            return candidato

        encontrados = sorted(
            caminho for caminho in pasta.rglob(nome)
            if caminho.is_file()
        ) if pasta.is_dir() else []
        if encontrados:
            return encontrados[0]

        sufixo = "__" + nome
        encontrados = sorted(
            caminho for caminho in pasta.rglob(f"*{sufixo}")
            if caminho.is_file()
        ) if pasta.is_dir() else []
        if encontrados:
            return encontrados[0]

    raise FileNotFoundError(
        f"nao foi possivel localizar {nome} na base graph_dataset do BRKGA"
    )


def ler_grafo(caminho):
    arestas = set()
    maior_vertice = -1
    with caminho.open(encoding="utf-8") as arquivo:
        for linha in arquivo:
            linha = linha.strip()
            if not linha or linha[0] in "#%":
                continue
            partes = linha.split()
            if len(partes) < 2:
                continue
            try:
                origem = int(partes[0])
                destino = int(partes[1])
            except ValueError:
                continue
            if origem == destino:
                maior_vertice = max(maior_vertice, origem)
                continue
            maior_vertice = max(maior_vertice, origem, destino)
            arestas.add((min(origem, destino), max(origem, destino)))

    adjacencias = [[] for _ in range(maior_vertice + 1)]
    for origem, destino in arestas:
        adjacencias[origem].append(destino)
        adjacencias[destino].append(origem)
    return adjacencias, len(arestas)


def avaliar_sequencia(adjacencias, sequencia):
    numero_vertices = len(adjacencias)
    queimado = [False] * numero_vertices
    vizinhos_queimados = [0] * numero_vertices
    fila_atual = []
    fila_seguinte = []
    total_queimados = 0
    proxima_fonte = 0
    rodadas = 0

    def queimar(vertice):
        nonlocal total_queimados
        if queimado[vertice]:
            return False
        queimado[vertice] = True
        total_queimados += 1
        for vizinho in adjacencias[vertice]:
            if queimado[vizinho]:
                continue
            vizinhos_queimados[vizinho] += 1
            if vizinhos_queimados[vizinho] == 2:
                fila_seguinte.append(vizinho)
        return True

    while total_queimados < numero_vertices:
        rodadas += 1
        mudou = False

        for vertice in fila_atual:
            mudou = queimar(vertice) or mudou
        fila_atual.clear()

        if total_queimados == numero_vertices:
            break

        if proxima_fonte < len(sequencia):
            vertice = sequencia[proxima_fonte]
            proxima_fonte += 1
            if not 0 <= vertice < numero_vertices or queimado[vertice]:
                raise ValueError(
                    f"sequencia possui fonte direta invalida: {vertice}"
                )
            mudou = queimar(vertice) or mudou

        fila_atual, fila_seguinte = fila_seguinte, fila_atual
        if not mudou and not fila_atual:
            raise ValueError("a sequencia nao queima todo o grafo")

    if proxima_fonte != len(sequencia):
        raise ValueError("a sequencia possui fontes desnecessarias")
    return rodadas


def extrair_lista(linha):
    conteudo = linha.split("[", 1)[1].split("]", 1)[0]
    return [int(valor) for valor in conteudo.split()]


def ler_saida_gvns(caminho, versao, numero_vertices):
    linhas = caminho.read_text(encoding="utf-8").splitlines()
    if len(linhas) < 3:
        raise ValueError(f"saida incompleta produzida por {versao}")

    cabecalho = next(csv.reader([linhas[0]]))
    valores = next(csv.reader([linhas[1]]))
    resultado = dict(zip(cabecalho, valores))

    if not linhas[2].startswith("sequence,"):
        raise ValueError("sequencia ausente na saida do GVNS")
    sequencia = extrair_lista(linhas[2])

    if versao == "GVNS_permutacao":
        if len(linhas) < 4 or not linhas[3].startswith("permutation,"):
            raise ValueError("permutacao ausente na saida")
        permutacao = extrair_lista(linhas[3])
        if sorted(permutacao) != list(range(numero_vertices)):
            raise ValueError("a solucao nao e uma permutacao completa")

    return resultado, sequencia


def criar_orcamentos(args, linhas_brkga, instancias, repeticoes):
    if args.tempo is not None:
        if args.tempo <= 0:
            raise ValueError("--tempo deve ser maior que zero")
        return {instancia: args.tempo for instancia in instancias}, "fixo"

    referencia = args.referencia_tempo or "V5_reparo_combinado"
    versoes_existentes = sorted({linha["version"] for linha in linhas_brkga})
    if referencia != "media_brkga" and referencia not in versoes_existentes:
        raise ValueError(
            "referencia de tempo desconhecida. Disponiveis: "
            + ", ".join(versoes_existentes + ["media_brkga"])
        )

    orcamentos = {}
    for instancia in instancias:
        tempos = []
        for linha in linhas_brkga:
            repeticao = int(linha["trial"])
            if linha["instance"] != instancia or repeticao not in repeticoes:
                continue
            if referencia != "media_brkga" and linha["version"] != referencia:
                continue
            tempos.append(float(linha["elapsed_us"]) / 1_000_000.0)
        if not tempos:
            raise ValueError(f"faltam tempos de referencia para {instancia}")
        orcamentos[instancia] = statistics.mean(tempos)
    return orcamentos, referencia


def salvar_configuracao(caminho, configuracao):
    if caminho.exists():
        anterior = {
            linha["parameter"]: linha["value"]
            for linha in ler_csv(caminho)
        }
        if anterior != configuracao:
            raise ValueError(
                "a pasta de saida contem outra configuracao; "
                "use outra pasta em --saida"
            )
        return

    with caminho.open("w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=["parameter", "value"])
        escritor.writeheader()
        for parametro, valor in configuracao.items():
            escritor.writerow({"parameter": parametro, "value": valor})


def executar_gvns(
    versao,
    executavel,
    instancia,
    repeticao,
    tempo,
    arquivo_temporario,
):
    comando = [
        str(executavel),
        str(instancia),
        "--tempo",
        f"{tempo:.9f}",
        "--seed",
        str(repeticao),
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

    return {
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
        "stop_reason": resultado["motivo_parada"],
    }


def resumir(linhas_brkga, linhas_gvns, repeticoes, pasta_saida):
    brkga_selecionado = [
        {
            "version": linha["version"],
            "instance": linha["instance"],
            "trial": int(linha["trial"]),
            "fitness": int(float(linha["fitness"])),
            "elapsed_us": float(linha["elapsed_us"]),
        }
        for linha in linhas_brkga
        if int(linha["trial"]) in repeticoes
    ]
    gvns_normalizado = [
        {
            "version": linha["version"],
            "instance": linha["instance"],
            "trial": int(linha["trial"]),
            "fitness": int(float(linha["fitness"])),
            "elapsed_us": float(linha["elapsed_us"]),
        }
        for linha in linhas_gvns
        if int(linha["trial"]) in repeticoes
    ]
    todas = brkga_selecionado + gvns_normalizado

    agrupado = defaultdict(list)
    for linha in todas:
        agrupado[(linha["version"], linha["instance"])].append(linha)

    caminho_resumo = pasta_saida / "resumo_por_instancia.csv"
    campos_resumo = [
        "version",
        "instance",
        "runs",
        "mean_fitness",
        "best_fitness",
        "stdev_fitness",
        "mean_time_ms",
    ]
    with caminho_resumo.open("w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=campos_resumo)
        escritor.writeheader()
        for chave in sorted(agrupado):
            linhas = agrupado[chave]
            fitness = [linha["fitness"] for linha in linhas]
            tempos = [linha["elapsed_us"] / 1000.0 for linha in linhas]
            escritor.writerow(
                {
                    "version": chave[0],
                    "instance": chave[1],
                    "runs": len(linhas),
                    "mean_fitness": f"{statistics.mean(fitness):.6f}",
                    "best_fitness": min(fitness),
                    "stdev_fitness": f"{statistics.pstdev(fitness):.6f}",
                    "mean_time_ms": f"{statistics.mean(tempos):.6f}",
                }
            )

    melhor_por_instancia = {}
    for linha in todas:
        instancia = linha["instance"]
        melhor_por_instancia[instancia] = min(
            linha["fitness"],
            melhor_por_instancia.get(instancia, linha["fitness"]),
        )

    por_versao = defaultdict(list)
    for linha in todas:
        por_versao[linha["version"]].append(linha)

    medias_por_instancia = {
        chave: statistics.mean(linha["fitness"] for linha in linhas)
        for chave, linhas in agrupado.items()
    }
    melhor_media_por_instancia = {}
    for (_, instancia), media in medias_por_instancia.items():
        melhor_media_por_instancia[instancia] = min(
            media,
            melhor_media_por_instancia.get(instancia, media),
        )

    caminho_geral = pasta_saida / "resumo_geral.csv"
    campos_gerais = [
        "version",
        "runs",
        "mean_fitness",
        "mean_gap_percent",
        "mean_time_ms",
        "instance_wins_or_ties",
    ]
    linhas_gerais = []
    for versao in sorted(por_versao):
        linhas = por_versao[versao]
        gaps = [
            100.0
            * (linha["fitness"] - melhor_por_instancia[linha["instance"]])
            / melhor_por_instancia[linha["instance"]]
            for linha in linhas
        ]
        vitorias = sum(
            abs(media - melhor_media_por_instancia[instancia]) < 1e-12
            for (nome, instancia), media in medias_por_instancia.items()
            if nome == versao
        )
        linha_geral = {
            "version": versao,
            "runs": len(linhas),
            "mean_fitness": f"{statistics.mean(l["fitness"] for l in linhas):.6f}",
            "mean_gap_percent": f"{statistics.mean(gaps):.6f}",
            "mean_time_ms": f"{statistics.mean(l["elapsed_us"] for l in linhas) / 1000.0:.6f}",
            "instance_wins_or_ties": vitorias,
        }
        linhas_gerais.append(linha_geral)

    with caminho_geral.open("w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=campos_gerais)
        escritor.writeheader()
        escritor.writerows(linhas_gerais)

    por_chave = {
        (linha["version"], linha["instance"], linha["trial"]): linha
        for linha in todas
    }
    versoes_brkga = sorted({linha["version"] for linha in brkga_selecionado})
    versoes_gvns = sorted({linha["version"] for linha in gvns_normalizado})
    campos_pareados = ["gvns", "brkga", "wins", "ties", "losses"]
    caminho_pareado = pasta_saida / "comparacao_pareada.csv"
    with caminho_pareado.open("w", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=campos_pareados)
        escritor.writeheader()
        for gvns in versoes_gvns:
            for brkga in versoes_brkga:
                vitorias = empates = derrotas = 0
                for instancia in melhor_por_instancia:
                    for repeticao in repeticoes:
                        esquerda = por_chave.get((gvns, instancia, repeticao))
                        direita = por_chave.get((brkga, instancia, repeticao))
                        if esquerda is None or direita is None:
                            continue
                        if esquerda["fitness"] < direita["fitness"]:
                            vitorias += 1
                        elif esquerda["fitness"] == direita["fitness"]:
                            empates += 1
                        else:
                            derrotas += 1
                escritor.writerow(
                    {
                        "gvns": gvns,
                        "brkga": brkga,
                        "wins": vitorias,
                        "ties": empates,
                        "losses": derrotas,
                    }
                )

    print("\nResumo geral")
    print(
        f"{'versao':28} {'media':>9} {'gap':>9} "
        f"{'tempo_ms':>12} {'vitorias':>9}"
    )
    for linha in linhas_gerais:
        print(
            f"{linha['version']:28} "
            f"{float(linha['mean_fitness']):9.3f} "
            f"{float(linha['mean_gap_percent']):8.2f}% "
            f"{float(linha['mean_time_ms']):12.1f} "
            f"{linha['instance_wins_or_ties']:9}"
        )


def main():
    args = ler_argumentos()
    resultados_brkga = args.resultados_brkga.resolve()
    pasta_saida = args.saida.resolve()

    if not resultados_brkga.is_file():
        raise FileNotFoundError(resultados_brkga)
    for executavel in VERSOES_GVNS.values():
        if not executavel.is_file():
            raise FileNotFoundError(
                f"execute make antes do benchmark: {executavel}"
            )
    if args.repeticoes <= 0:
        raise ValueError("--repeticoes deve ser maior que zero")
    if args.semente_inicial < 0:
        raise ValueError("--semente-inicial nao pode ser negativa")

    linhas_brkga = ler_csv(resultados_brkga)
    repeticoes = set(
        range(args.semente_inicial, args.semente_inicial + args.repeticoes)
    )
    repeticoes_disponiveis = {int(linha["trial"]) for linha in linhas_brkga}
    if not repeticoes.issubset(repeticoes_disponiveis):
        raise ValueError(
            "as repeticoes pedidas nao estao todas nos resultados do BRKGA"
        )

    instancias = list(dict.fromkeys(linha["instance"] for linha in linhas_brkga))
    caminhos = {nome: localizar_instancia(nome) for nome in instancias}
    orcamentos, referencia = criar_orcamentos(
        args,
        linhas_brkga,
        instancias,
        repeticoes,
    )

    pasta_saida.mkdir(parents=True, exist_ok=True)
    configuracao = {
        "repeticoes": str(args.repeticoes),
        "semente_inicial": str(args.semente_inicial),
        "referencia_tempo": referencia,
        "resultados_brkga": str(resultados_brkga),
    }
    for instancia in instancias:
        configuracao[f"tempo_{instancia}"] = f"{orcamentos[instancia]:.9f}"
    salvar_configuracao(pasta_saida / "configuracao.csv", configuracao)

    caminho_bruto = pasta_saida / "resultados_gvns.csv"
    concluidos = set()
    if caminho_bruto.exists():
        for linha in ler_csv(caminho_bruto):
            concluidos.add(
                (linha["version"], linha["instance"], int(linha["trial"]))
            )

    total = len(VERSOES_GVNS) * len(instancias) * len(repeticoes)
    pendentes = total - len(concluidos)
    segundos_estimados = sum(orcamentos.values()) * len(repeticoes) * 2
    print(f"Execucoes totais: {total}; pendentes: {pendentes}")
    print(
        "Tempo estimado somente dos algoritmos: "
        f"{segundos_estimados / 60.0:.1f} minutos"
    )
    print(f"Referencia de tempo: {referencia}")

    arquivo_novo = not caminho_bruto.exists()
    with caminho_bruto.open("a", newline="", encoding="utf-8") as arquivo:
        escritor = csv.DictWriter(arquivo, fieldnames=CAMPOS_BRUTOS)
        if arquivo_novo:
            escritor.writeheader()
            arquivo.flush()

        executadas = len(concluidos)
        for versao, executavel in VERSOES_GVNS.items():
            for nome_instancia in instancias:
                for repeticao in sorted(repeticoes):
                    chave = (versao, nome_instancia, repeticao)
                    if chave in concluidos:
                        continue

                    with tempfile.TemporaryDirectory() as pasta_temporaria:
                        saida_temporaria = (
                            Path(pasta_temporaria) / "resultado.csv"
                        )
                        linha = executar_gvns(
                            versao,
                            executavel,
                            caminhos[nome_instancia],
                            repeticao,
                            orcamentos[nome_instancia],
                            saida_temporaria,
                        )

                    escritor.writerow(linha)
                    arquivo.flush()
                    executadas += 1
                    print(
                        f"[{executadas}/{total}] {versao} "
                        f"{nome_instancia} semente={repeticao} "
                        f"fitness={linha['fitness']}"
                    )

    linhas_gvns = ler_csv(caminho_bruto)
    resumir(linhas_brkga, linhas_gvns, repeticoes, pasta_saida)
    print(f"\nResultados salvos em: {pasta_saida}")


if __name__ == "__main__":
    main()
