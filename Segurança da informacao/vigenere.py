TAMANHO_MAXIMO = 100
TAMANHO_ALFABETO = 26


def deslocar_caractere(caractere, deslocamento):
    if "a" <= caractere <= "z":
        base = ord("a")
    elif "A" <= caractere <= "Z":
        base = ord("A")
    else:
        return caractere

    posicao = ord(caractere) - base
    nova_posicao = (posicao + deslocamento) % TAMANHO_ALFABETO
    return chr(base + nova_posicao)


def eh_letra(caractere):
    return "a" <= caractere <= "z" or "A" <= caractere <= "Z"


def cifra_vigenere(mensagem, chave, opcao):
    chave = chave.upper()
    resultado = ""
    indice_chave = 0

    for caractere in mensagem:
        if eh_letra(caractere):
            deslocamento = ord(chave[indice_chave % len(chave)]) - ord("A")
            if opcao == "D":
                deslocamento = -deslocamento
            resultado += deslocar_caractere(caractere, deslocamento)
            indice_chave += 1 
        else:
            resultado += caractere

    return resultado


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
        chave = input("Digite a chave (somente letras de A a Z, sem acentos): ").strip()
        if len(chave) > 0 and all(eh_letra(c) for c in chave):
            return chave
        print("Chave inválida. Use apenas letras de A a Z, sem espaços, números ou acentos.")


def ler_opcao():
    while True:
        opcao = input("Digite C para cifrar ou D para decifrar: ").strip().upper()
        if opcao in ("C", "D"):
            return opcao
        print("Opção inválida.")


def main():
    print("=== CIFRA DE VIGENÈRE ===")
    mensagem = ler_mensagem()
    chave = ler_chave()
    opcao = ler_opcao()

    resultado = cifra_vigenere(mensagem, chave, opcao)

    if opcao == "C":
        print(f"Mensagem cifrada: {resultado}")
    else:
        print(f"Mensagem decifrada: {resultado}")


if __name__ == "__main__":
    main()