#!/usr/bin/env bash
set -euo pipefail

if [[ $# -lt 2 ]]; then
    echo "Uso: $0 <pasta_dos_grafos> <pasta_de_saida>" >&2
    exit 1
fi

PASTA_GRAFOS="$(realpath "$1")"
PASTA_SAIDA="$(realpath -m "$2")"

REPETICOES="${REPETICOES:-15}"
TEMPO="${TEMPO:-300}"
SEMENTE_INICIAL="${SEMENTE_INICIAL:-20261120}"
LIMITE_INSTANCIAS="${LIMITE_INSTANCIAS:-0}"
TRABALHADORES="${TRABALHADORES:-1}"

PASTA_REPOSITORIO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
EXECUTAVEL="$PASTA_REPOSITORIO/gvns-2queima"

[[ -d "$PASTA_GRAFOS" ]] || { echo "Pasta inexistente: $PASTA_GRAFOS" >&2; exit 1; }
[[ -x "$EXECUTAVEL" ]] || { echo "Compile primeiro: make gvns-2queima" >&2; exit 1; }
[[ "$REPETICOES" =~ ^[1-9][0-9]*$ ]] || { echo "REPETICOES invalido" >&2; exit 1; }
[[ "$TRABALHADORES" =~ ^[1-9][0-9]*$ ]] || { echo "TRABALHADORES invalido" >&2; exit 1; }

if (( TRABALHADORES > 1 )) &&
   (( BASH_VERSINFO[0] < 5 ||
      (BASH_VERSINFO[0] == 5 && BASH_VERSINFO[1] < 1) )); then
    echo "TRABALHADORES > 1 exige Bash 5.1 ou mais recente" >&2
    exit 1
fi

PASTA_RESULTADOS="$PASTA_SAIDA/por_grafo/resultados"
PASTA_CONVERGENCIA="$PASTA_SAIDA/por_grafo/convergencia"
mkdir -p "$PASTA_RESULTADOS" "$PASTA_CONVERGENCIA"

mapfile -d '' GRAFOS < <(find "$PASTA_GRAFOS" -maxdepth 1 -type f -name '*.txt' -print0 | sort -z)
[[ ${#GRAFOS[@]} -gt 0 ]] || { echo "Nenhum grafo .txt encontrado" >&2; exit 1; }

if (( LIMITE_INSTANCIAS > 0 && LIMITE_INSTANCIAS < ${#GRAFOS[@]} )); then
    GRAFOS=("${GRAFOS[@]:0:LIMITE_INSTANCIAS}")
fi

resultado_completo() {
    local arquivo_resultado="$1"
    local arquivo_convergencia="$2"
    local linhas_resultado finais_convergencia

    [[ -f "$arquivo_resultado" && -f "$arquivo_convergencia" ]] || return 1
    linhas_resultado=$(($(wc -l < "$arquivo_resultado") - 1))
    finais_convergencia=$(awk -F, 'NR > 1 && $NF == "end" { total++ } END { print total + 0 }' "$arquivo_convergencia")
    [[ "$linhas_resultado" -eq "$REPETICOES" && "$finais_convergencia" -eq "$REPETICOES" ]]
}

guardar_incompleto() {
    local arquivo="$1"
    if [[ -f "$arquivo" ]]; then
        mv "$arquivo" "$arquivo.incompleto.$(date +%s%N)"
    fi
}

executar_grafo() {
    local indice="$1"
    local grafo="$2"
    local nome resultado convergencia

    nome="$(basename "${grafo%.txt}")"
    resultado="$PASTA_RESULTADOS/$nome.csv"
    convergencia="$PASTA_CONVERGENCIA/$nome.csv"

    if resultado_completo "$resultado" "$convergencia"; then
        echo "[$((indice + 1))/$total] $nome: ja concluido"
        return 0
    fi

    guardar_incompleto "$resultado"
    guardar_incompleto "$convergencia"

    echo "[$((indice + 1))/$total] executando $nome (GVNS)"
    "$EXECUTAVEL" "$grafo" \
        --com-reversao \
        --tempo "$TEMPO" \
        --kmax 4 \
        --sem-melhoria 244 \
        --avaliacoes-vizinhanca 296 \
        --avaliacoes-vnd 5503 \
        --avaliacoes-vnd-inicial 4712 \
        --fracao-vnd-inicial 0.2906 \
        --limite-avaliacoes 0 \
        --trials "$REPETICOES" \
        --seed "$SEMENTE_INICIAL" \
        --output "$resultado" \
        --convergence "$convergencia"

    echo "[$((indice + 1))/$total] $nome: concluido"
}

esperar_um_trabalhador() {
    local pid_concluido=""

    if ! wait -n -p pid_concluido; then
        echo "Um trabalhador terminou com erro" >&2
        houve_falha=1
    fi

    if [[ -n "$pid_concluido" ]]; then
        unset 'trabalhadores_ativos[$pid_concluido]'
    fi
}

total=${#GRAFOS[@]}
houve_falha=0
declare -A trabalhadores_ativos=()

echo "Executando com $TRABALHADORES trabalhador(es) independente(s)"

for indice in "${!GRAFOS[@]}"; do
    executar_grafo "$indice" "${GRAFOS[$indice]}" &
    pid=$!
    trabalhadores_ativos[$pid]="${GRAFOS[$indice]}"

    if (( ${#trabalhadores_ativos[@]} >= TRABALHADORES )); then
        esperar_um_trabalhador
    fi
done

while (( ${#trabalhadores_ativos[@]} > 0 )); do
    esperar_um_trabalhador
done

if (( houve_falha )); then
    echo "Experimento interrompido porque pelo menos um grafo falhou" >&2
    exit 1
fi

consolidar_csvs() {
    local pasta_origem="$1"
    local destino="$2"
    local temporario="$destino.tmp"
    local primeiro=1

    : > "$temporario"
    while IFS= read -r -d '' arquivo; do
        if (( primeiro )); then
            cat "$arquivo" >> "$temporario"
            primeiro=0
        else
            tail -n +2 "$arquivo" >> "$temporario"
        fi
    done < <(find "$pasta_origem" -maxdepth 1 -type f -name '*.csv' -print0 | sort -z)
    mv "$temporario" "$destino"
}

consolidar_csvs "$PASTA_RESULTADOS" "$PASTA_SAIDA/resultados.csv"
consolidar_csvs "$PASTA_CONVERGENCIA" "$PASTA_SAIDA/convergencia.csv"

echo "Experimento concluido: $PASTA_SAIDA"
