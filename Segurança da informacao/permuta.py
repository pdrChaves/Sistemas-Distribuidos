TAMANHO_MAXIMO = 100


def ordem_do_bloco(chave, tamanho_bloco):
    return [posicao for posicao in chave if posicao < tamanho_bloco]


def cifrar_bloco(bloco, chave):
    ordem = ordem_do_bloco(chave, len(bloco))
    return "".join(bloco[posicao] for posicao in ordem)


def decifrar_bloco(bloco, chave):
    ordem = ordem_do_bloco(chave, len(bloco))
    original = [""] * len(bloco)
    for i, posicao in enumerate(ordem):
        original[posicao] = bloco[i]
    return "".join(original)


def cifra_permuta(mensagem, chave, opcao):
    tamanho = len(chave)
    resultado = ""
    for inicio in range(0, len(mensagem), tamanho):
        bloco = mensagem[inicio:inicio + tamanho]
        if opcao == "C":
            resultado += cifrar_bloco(bloco, chave)
        else:
            resultado += decifrar_bloco(bloco, chave)
    return resultado


def converter_chave(texto):
    texto = texto.replace(",", " ").strip()
    partes = texto.split() if " " in texto else list(texto)

    if not all(parte.isdigit() for parte in partes):
        return None

    numeros = [int(parte) for parte in partes]
    if len(numeros) < 2 or sorted(numeros) != list(range(1, len(numeros) + 1)):
        return None

    return [numero - 1 for numero in numeros]


def ler_mensagem():
    while True:
        mensagem = input(f"Digite a mensagem (máx. {TAMANHO_MAXIMO} caracteres): ")
        if len(mensagem) == 0:
            print("A mensagem não pode ser vazia.")
        elif len(mensagem) > TAMANHO_MAXIMO:
            print(f"A mensagem tem {len(mensagem)} caracteres. O máximo é {TAMANHO_MAXIMO}.")
        else:
            return mensagem


def ler_chave():
    while True:
        texto = input("Digite a chave (permutação de 1 a n, ex.: 3142 ou 3 1 4 2): ")
        chave = converter_chave(texto)
        if chave is not None:
            return chave
        print("Chave inválida. Use cada número de 1 até n uma única vez (mínimo 2 números).")


def ler_opcao():
    while True:
        opcao = input("Digite C para cifrar ou D para decifrar: ").strip().upper()
        if opcao in ("C", "D"):
            return opcao
        print("Opção inválida.")


def main():
    print("=== CIFRA DE PERMUTAÇÃO ===")
    mensagem = ler_mensagem()
    chave = ler_chave()
    opcao = ler_opcao()

    resultado = cifra_permuta(mensagem, chave, opcao)

    if opcao == "C":
        print(f"Mensagem cifrada: {resultado}")
    else:
        print(f"Mensagem decifrada: {resultado}")


if __name__ == "__main__":
    main()