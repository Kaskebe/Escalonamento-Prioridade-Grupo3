"""Confere o simulador pelo terminal usando somente a biblioteca padrão do Python."""

import argparse
import os
from pathlib import Path
import re
import subprocess

PASTA = Path(__file__).resolve().parent
AVISO_INVALIDO = "Entrada inválida. Digite um número inteiro no intervalo indicado."


def executar(programa, entrada, ambiente=None):
    return subprocess.run(
        [str(programa)], input=entrada, capture_output=True, encoding="utf-8",
        env=ambiente, timeout=15,
    )


def conferir_saida(nome, saida, ordem, linhas, gantt, resumo):
    ordem_obtida = re.search(r"^Ordem de execução: (.+)$", saida, re.MULTILINE)
    assert ordem_obtida and ordem_obtida[1] == ordem, f"{nome}: ordem incorreta"

    cadastro = re.findall(r"^(P\d+)([ ]+\d+[ ]+\d+[ ]+\d+)$", saida, re.MULTILINE)
    processos_obtidos = [id_processo + " " + " ".join(dados.split())
                         for id_processo, dados in cadastro]
    processos_esperados = [" ".join(linha.split()[:4]) for linha in linhas]
    assert processos_obtidos == processos_esperados, f"{nome}: cadastro incorreto"

    tabela = re.findall(r"^P\d+(?:[ ]+\d+){8}$", saida, re.MULTILINE)
    tabela = [" ".join(linha.split()) for linha in tabela]
    assert tabela == linhas, f"{nome}: métricas individuais incorretas: {tabela}"

    intervalos = re.findall(r"(?:P\d+|CPU ociosa) \[\d+, \d+\)", saida)
    assert intervalos == gantt, f"{nome}: intervalos incorretos: {intervalos}"

    padrao = (
        r"Tempo médio de espera: (\S+)\n"
        r"Tempo médio de retorno: (\S+)\n"
        r"Tempo médio de resposta: (\S+)\n"
        r"Tempo total da simulação: (\S+)\n"
        r"Vazão \(Throughput\): (\S+) processo"
    )
    metricas = re.search(padrao, saida)
    assert metricas and metricas.groups() == tuple(resumo.split()), f"{nome}: médias ou vazão incorretas"


def conferir_caso(programa, nome, ordem, linhas, gantt, resumo, invalidas=0):
    entrada = (PASTA / (nome + ".txt")).read_text(encoding="ascii")
    resultado = executar(programa, entrada)
    assert resultado.returncode == 0 and not resultado.stderr, f"{nome}: {resultado.stderr}"
    assert resultado.stdout.count(AVISO_INVALIDO) == invalidas, f"{nome}: validação incorreta"
    conferir_saida(nome, resultado.stdout, ordem, linhas, gantt, resumo)
    print(f"OK  {nome}")


def conferir_quantidade_maxima(programa):
    quantidade = 1000
    duracao = 1_000_000_000
    entrada = f"{quantidade}\n" + f"{duracao}\n{duracao}\n0\n" * quantidade
    resultado = executar(programa, entrada)
    assert resultado.returncode == 0 and not resultado.stderr, resultado.stderr
    ordem = " -> ".join(f"P{i}" for i in range(1, quantidade + 1))
    linhas = [
        f"P{i} {duracao} {duracao} 0 {i * duracao} {(i + 1) * duracao} "
        f"{i * duracao} {(i - 1) * duracao} {(i - 1) * duracao}"
        for i in range(1, quantidade + 1)
    ]
    gantt = [f"CPU ociosa [0, {duracao})"]
    gantt += [f"P{i} [{i * duracao}, {(i + 1) * duracao})" for i in range(1, quantidade + 1)]
    conferir_saida("quantidade_maxima", resultado.stdout, ordem, linhas, gantt,
                   "499500000000.0000 500500000000.0000 499500000000.0000 "
                   "1001000000000 9.99000999001e-10")
    print("OK  quantidade_maxima")


def conferir_falhas_alocacao(programa):
    entrada = (PASTA / "exemplo_obrigatorio.txt").read_text(encoding="ascii")
    for chamada in range(1, 8):
        ambiente = dict(os.environ, FALHAR_MALLOC=str(chamada))
        resultado = executar(programa, entrada, ambiente)
        etapa = "cadastrar os processos" if chamada == 1 else "executar a simulação"
        assert resultado.returncode == 1, f"malloc {chamada}: {resultado.stderr}"
        assert resultado.stderr == f"Memória insuficiente para {etapa}.\n", resultado.stderr
        assert "Métricas individuais" not in resultado.stdout, resultado.stdout
        print(f"OK  falha_malloc_{chamada}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("simulador", type=Path)
    parser.add_argument("--falhas-alocacao", action="store_true",
                        help="testa as sete falhas de malloc com o binário preparado para isso")
    args = parser.parse_args()
    programa = args.simulador.resolve()

    conferir_caso(programa, "exemplo_obrigatorio", "P1 -> P3 -> P2",
                  ["P1 0 4 3 0 4 4 0 0", "P2 1 3 2 6 9 8 5 5", "P3 2 2 1 4 6 4 2 2"],
                  ["P1 [0, 4)", "P3 [4, 6)", "P2 [6, 9)"], "2.3333 5.3333 2.3333 9 0.3333")

    conferir_caso(programa, "processo_unico", "P1", ["P1 0 5 0 0 5 5 0 0"],
                  ["P1 [0, 5)"], "0.0000 5.0000 0.0000 5 0.2000")

    conferir_caso(programa, "empate_chegada", "P2 -> P3 -> P4 -> P1",
                  ["P1 4 1 2 8 9 5 4 4", "P2 0 5 2 0 5 5 0 0",
                   "P3 1 2 2 5 7 6 4 4", "P4 3 1 2 7 8 5 4 4"],
                  ["P2 [0, 5)", "P3 [5, 7)", "P4 [7, 8)", "P1 [8, 9)"],
                  "3.0000 5.2500 3.0000 9 0.4444")

    conferir_caso(programa, "empate_id", "P4 -> P2 -> P3 -> P1",
                  ["P1 0 2 2 6 8 8 6 6", "P2 0 3 1 2 5 5 2 2",
                   "P3 0 1 1 5 6 6 5 5", "P4 0 2 0 0 2 2 0 0"],
                  ["P4 [0, 2)", "P2 [2, 5)", "P3 [5, 6)", "P1 [6, 8)"],
                  "3.2500 5.2500 3.2500 8 0.5000")

    conferir_caso(programa, "cpu_ociosa", "P1 -> P2 -> P3",
                  ["P1 3 2 0 3 5 2 0 0", "P2 10 4 0 10 14 4 0 0", "P3 14 1 0 14 15 1 0 0"],
                  ["CPU ociosa [0, 3)", "P1 [3, 5)", "CPU ociosa [5, 10)",
                   "P2 [10, 14)", "P3 [14, 15)"], "0.0000 2.3333 0.0000 15 0.2000")

    conferir_caso(programa, "entradas_invalidas", "P1", ["P1 2 4 0 2 6 4 0 0"],
                  ["CPU ociosa [0, 2)", "P1 [2, 6)"], "0.0000 4.0000 0.0000 6 0.1667",
                  invalidas=16)

    conferir_caso(programa, "valores_limite", "P2 -> P1",
                  ["P1 1000000000 1000000000 1000000000 2000000000 3000000000 2000000000 1000000000 1000000000",
                   "P2 1000000000 1000000000 0 1000000000 2000000000 1000000000 0 0"],
                  ["CPU ociosa [0, 1000000000)", "P2 [1000000000, 2000000000)",
                   "P1 [2000000000, 3000000000)"],
                  "500000000.0000 1500000000.0000 500000000.0000 3000000000 6.66666666667e-10")

    entrada = (PASTA / "entrada_interrompida.txt").read_text(encoding="ascii")
    resultado = executar(programa, entrada)
    assert resultado.returncode == 1, resultado.returncode
    assert resultado.stderr == "Entrada encerrada antes de concluir o cadastro.\n", resultado.stderr
    assert "Métricas individuais" not in resultado.stdout, resultado.stdout
    print("OK  entrada_interrompida")

    conferir_quantidade_maxima(programa)
    if args.falhas_alocacao:
        conferir_falhas_alocacao(programa)


if __name__ == "__main__":
    main()
