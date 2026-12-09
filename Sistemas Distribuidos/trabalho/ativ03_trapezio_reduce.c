/*
Mesma ideia do outro aequivo, mas em vez de juntar tudo num vetor e somar na mao, o MPI_Reduce faz a soma direto.
*/
#include <stdio.h>
#include <math.h>
#include "mpi.h"

double funcao(double x) {
    return exp(x);
}

int main(int argc, char** argv) {
    int rank, nprocs;
    int raiz = 0;
    int n = 100;
    double a = 0.0, b = 1.0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    double h = (b - a) / n;

    // mesma divisao do outro arquivo, se nao fechar certinho os primeiros ganham 1 a mais
    int local_n = n / nprocs;
    int sobra = n % nprocs;
    int primeiro;

    if (rank < sobra) {
        local_n++;
        primeiro = rank * local_n;
    } else {
        primeiro = rank * local_n + sobra;
    }

    double local_a = a + primeiro * h;
    double local_b = local_a + local_n * h;

    double local_soma = (funcao(local_a) + funcao(local_b)) / 2.0;
    for (int i = 1; i < local_n; i++) {
        local_soma += funcao(local_a + i * h);
    }
    double local_integral = h * local_soma;

    /*
    diferenca do outro arquivo: com o MPI_SUM o Reduce ja soma a integral de todo mundo e entrega o total pronto na raiz, sem vetor e sem laco
    */
    double total = 0.0;
    MPI_Reduce(&local_integral, &total, 1, MPI_DOUBLE, MPI_SUM, raiz, MPI_COMM_WORLD);

    // so a raiz tem o total, entao so ela imprime
    if (rank == raiz) {
        printf("===== Trapezio com MPI_Reduce =====\n");
        printf("Processos (np): %d\n", nprocs);
        printf("Intervalo: [%.2f, %.2f]\n", a, b);
        printf("Subintervalos (n): %d\n", n);
        printf("Valor da integral: %.6f\n", total);
    }

    MPI_Finalize();
    return 0;
}
