/*
É o programa da atividade 01 dividindo a conta entre varios processos
Cada processo q calcula os pontos x1 = a + h*(q+1), x(i+1) = x(i) + p*h, com a < x(i) < b
Ai cada um multiplica a sua soma pelo h e manda pro rank 0
O rank 0 fica com as pontas, h * [f(x0)/2 + f(xn)/2], soma tudo e mostra o resultado
*/
#include <stdio.h>
#include <math.h>
#include "mpi.h"

double funcao(double x) {
    return exp(x);
}

int main(int argc, char** argv) {
    // o slide fala que cada processo precisa saber isso aqui:
    int rank, nprocs;   // o ranque q e quantos processos tem o p
    double inicio = 0.0, fim = 1.0; // o intervalo inteiro de a e b
    int qtd_trap = 100; // quantos subintervalos n
    int etiqueta = 0;   

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    double base = (fim - inicio) / qtd_trap;

    /*
    Cada processo comeca no ponto i = q+1 e vai pulando de p em p
    Usei o indice inteiro em vez de ir somando direto no x porque com double
    o ultimo x podia dar tipo 0.99999 e entrar na conta com i < n eu garanto que a < x < b
    */
    double soma = 0.0;
    for (int i = rank + 1; i < qtd_trap; i += nprocs) {
        soma += funcao(inicio + i * base);
    }
    double minha_parte = base * soma;

    if (rank != 0) {
        // quem nao e o rank 0 so passa a sua parte pra frente
        MPI_Send(&minha_parte, 1, MPI_DOUBLE, 0, etiqueta, MPI_COMM_WORLD);
    } else {
        // o rank 0 soma as pontas
        double total = minha_parte + base * (funcao(inicio) / 2.0 + funcao(fim) / 2.0);
        double recebido;

        // depois vai recebendo a parte de cada um e somando
        for (int origem = 1; origem < nprocs; origem++) {
            MPI_Recv(&recebido, 1, MPI_DOUBLE, origem, etiqueta, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            total += recebido;
        }

        // so o rank 0 imprime, senao sai a mesma coisa repetida
        printf("===== Trapezio Paralelo (divisao ciclica) =====\n");
        printf("Processos (p): %d\n", nprocs);
        printf("Intervalo: [%.2f, %.2f]\n", inicio, fim);
        printf("Subintervalos (n): %d\n", qtd_trap);
        printf("Base (h): %.6f\n", base);
        printf("Integral aproximada: %.6f\n", total);
    }

    MPI_Finalize();
    return 0;
}
