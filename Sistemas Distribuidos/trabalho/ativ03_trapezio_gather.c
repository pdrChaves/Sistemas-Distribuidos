/*
Aqui eu juntei o resultado de cada processo com o MPI_Gather que pega a integral de todo mundo e coloca num vetor la no processo raiz.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "mpi.h"

double funcao(double x) {
    return exp(x);
}

int main(int argc, char** argv) {
    int rank, nprocs;
    int raiz = 0;   // o rank 0 e a raiz, ele que recebe e soma tudo
    int n = 100;
    double a = 0.0, b = 1.0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &nprocs);

    double h = (b - a) / n;

    /*
    Divisao dos subintervalos entre os processos.
    Como 100 nem sempre divide certinho
    os primeiros processos ganham 1 subintervalo a mais ate acabar a sobra.
    Assim nao fica nenhum pedaco do intervalo sem calcular.
    */
    int local_n = n / nprocs;
    int sobra = n % nprocs;
    int primeiro; 

    if (rank < sobra) {
        local_n++;
        primeiro = rank * local_n;
    } else {
        primeiro = rank * local_n + sobra;
    }

    // sabendo o primeiro, da pra achar onde o pedaco comeca e termina
    double local_a = a + primeiro * h;
    double local_b = local_a + local_n * h;

    // pontas divididas por 2 e depois os pontos do meio
    double local_soma = (funcao(local_a) + funcao(local_b)) / 2.0;
    for (int i = 1; i < local_n; i++) {
        local_soma += funcao(local_a + i * h);
    }
    double local_integral = h * local_soma;

    // so a raiz precisa do vetor, entao so ela aloca, 1 double pra cada processo
    double *integrais = NULL;
    if (rank == raiz) {
        integrais = (double*) malloc(nprocs * sizeof(double));
    }

    // todo mundo chama o Gather, e a parte de cada um cai no vetor na posicao do seu rank
    MPI_Gather(&local_integral, 1, MPI_DOUBLE,
               integrais, 1, MPI_DOUBLE,
               raiz, MPI_COMM_WORLD);

    if (rank == raiz) {
        // o Gather nao soma nada, so junta e a soma eu faco na mao
        double total = 0.0;
        for (int i = 0; i < nprocs; i++) {
            total += integrais[i];
        }

        printf("===== Trapezio com MPI_Gather =====\n");
        printf("Processos (np): %d\n", nprocs);
        printf("Intervalo: [%.2f, %.2f]\n", a, b);
        printf("Subintervalos (n): %d\n", n);
        printf("Valor da integral: %.6f\n", total);

        free(integrais);// libera o vetor que foi alocado la em cima
    }

    MPI_Finalize();
    return 0;
}
