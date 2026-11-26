import time

contador_divisoes = 0

def eh_primo_v1(n):
    global contador_divisoes
    divisores = 0
    for i in range(1, n + 1):
        contador_divisoes += 1
        if n % i == 0:
            divisores += 1
    return divisores == 2

def eh_primo_v2(n):
    global contador_divisoes
    if n < 2:
        return False
    for i in range(2, n):
        contador_divisoes += 1
        if n % i == 0:
            return False
    return True

def eh_primo_v3(n):
    global contador_divisoes
    if n < 2:
        return False
    if n == 2:
        return True
    contador_divisoes += 1
    if n % 2 == 0:
        return False
    i = 3
    while i * i <= n:
        contador_divisoes += 1
        if n % i == 0:
            return False
        i += 2
    return True


VERSOES = {"1v": eh_primo_v1, "2v": eh_primo_v2, "3v": eh_primo_v3}
NUMEROS = [10, 100, 1000, 10000]
REPETICOES = 5


def medir(funcao, limite):
    global contador_divisoes
    melhor_tempo = float("inf")
    for _ in range(REPETICOES):
        contador_divisoes = 0
        inicio = time.perf_counter()
        primos = sum(1 for n in range(1, limite + 1) if funcao(n))
        fim = time.perf_counter()
        melhor_tempo = min(melhor_tempo, (fim - inicio) * 1000)
    return primos, contador_divisoes, melhor_tempo


def main():
    resultados = {}
    for numero in NUMEROS:
        for nome, funcao in VERSOES.items():
            resultados[(numero, nome)] = medir(funcao, numero)

    for numero in NUMEROS:
        quantidades = {resultados[(numero, nome)][0] for nome in VERSOES}
        assert len(quantidades) == 1, f"Versões divergem para N={numero}"

    print("TEMPO (ms) para verificar todos os números de 1 até N")
    print(f"{'numero':>8} {'1v':>12} {'2v':>12} {'3v':>12}")
    for numero in NUMEROS:
        linha = [f"{resultados[(numero, nome)][2]:12.3f}" for nome in VERSOES]
        print(f"{numero:>8} " + " ".join(linha))

    print("\nDIVISÕES realizadas para verificar todos os números de 1 até N")
    print(f"{'numero':>8} {'1v':>12} {'2v':>12} {'3v':>12}")
    for numero in NUMEROS:
        linha = [f"{resultados[(numero, nome)][1]:12,}".replace(",", ".") for nome in VERSOES]
        print(f"{numero:>8} " + " ".join(linha))

    print("\nPrimos encontrados:", ", ".join(
        f"até {n}: {resultados[(n, '1v')][0]}" for n in NUMEROS))


if __name__ == "__main__":
    main()