#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int k, meu_ranque, num_process;
    int direita, esquerda, meu_valor, recebido;
    int etiq=1, cont=1, envio_ok=0, recebe_ok=0;
    long blocos=0;
    double soma=0.0, inicio, espera;

    MPI_Status estado;
    MPI_Request pedido_envia;
    MPI_Request pedido_recebe;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_process);

    direita = (meu_ranque + 1) % num_process;
    esquerda = (meu_ranque - 1 + num_process) % num_process;
    meu_valor = 100 + meu_ranque;

    if(argc > 1 && strcmp(argv[1], "bloqueante") == 0){
        MPI_Ssend(&meu_valor, cont, MPI_INT, direita, etiq, MPI_COMM_WORLD);
        MPI_Recv(&recebido, cont, MPI_INT, esquerda, etiq, MPI_COMM_WORLD, &estado);
        MPI_Finalize();
        return 0;
    }

    MPI_Issend(&meu_valor, cont, MPI_INT, direita, etiq, MPI_COMM_WORLD, &pedido_envia);

    if(meu_ranque == 0)
        Sleep(1000);

    MPI_Irecv(&recebido, cont, MPI_INT, esquerda, etiq, MPI_COMM_WORLD, &pedido_recebe);

    /* enquanto nao completa, faz trabalho util e confere com MPI_Test */
    inicio = MPI_Wtime();
    while(!envio_ok || !recebe_ok){
        for(k=1; k<=1000; k++)
            soma += 1.0 / (blocos * 1000.0 + k);
        blocos++;
        if(!envio_ok)  MPI_Test(&pedido_envia, &envio_ok, &estado);
        if(!recebe_ok) MPI_Test(&pedido_recebe, &recebe_ok, &estado);
    }
    espera = MPI_Wtime() - inicio;

    printf("Rank %d: enviei %d para %d, recebi %d de %d | esperou %.2f s, %ld blocos de trabalho\n",
           meu_ranque, meu_valor, direita, recebido, esquerda, espera, blocos);

    MPI_Finalize();
    return 0;
}