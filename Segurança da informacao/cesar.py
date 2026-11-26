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


def cifra_cesar(mensagem, chave, opcao):
    deslocamento = chave if opcao == "C" else -chave
    resultado = ""
    for caractere in mensagem:
        resultado += deslocar_caractere(caractere, deslocamento)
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
        try:
            return int(input("Digite a chave (número inteiro): "))
        except ValueError:
            print("Chave inválida. Digite um número inteiro.")


def ler_opcao():
    while True:
        opcao = input("Digite C para cifrar ou D para decifrar: ").strip().upper()
        if opcao in ("C", "D"):
            return opcao
        print("Opção inválida.")


def main():
    print("=== CIFRA DE CÉSAR ===")
    mensagem = ler_mensagem()
    chave = ler_chave()
    opcao = ler_opcao()

    resultado = cifra_cesar(mensagem, chave, opcao)

    if opcao == "C":
        print(f"Mensagem cifrada: {resultado}")
    else:
        print(f"Mensagem decifrada: {resultado}")


if __name__ == "__main__":
    main()