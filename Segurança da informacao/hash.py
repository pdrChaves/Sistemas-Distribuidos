TAMANHO_MAXIMO = 100
MODULO_32_BITS = 2 ** 32  


def funcao_hash(mensagem):
    valor = 5381
    for caractere in mensagem:
        valor = (valor * 33 + ord(caractere)) % MODULO_32_BITS

    valor ^= valor >> 16
    valor = (valor * 0x45D9F3B) % MODULO_32_BITS
    valor ^= valor >> 16

    return f"{valor % 100:02d}"


def ler_mensagem():
    while True:
        mensagem = input(f"Digite a mensagem (máx. {TAMANHO_MAXIMO} caracteres): ")
        if len(mensagem) == 0:
            print("A mensagem não pode ser vazia.")
        elif len(mensagem) > TAMANHO_MAXIMO:
            print(f"A mensagem tem {len(mensagem)} caracteres. O máximo é {TAMANHO_MAXIMO}.")
        else:
            return mensagem


def main():
    print("=== FUNÇÃO HASH ===")
    mensagem = ler_mensagem()
    print(f"Código HASH: {funcao_hash(mensagem)}")


if __name__ == "__main__":
    main()