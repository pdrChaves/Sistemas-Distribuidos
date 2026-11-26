#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int i, meu_ranque, num_process;
    int pot2, destino, meu_valor;
    int reducao, recebido, etiq=1, cont=1;

    MPI_Status estado;
    MPI_Request pedido_envia;
    MPI_Request pedido_recebe;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_process);
    /* aborta se número de procesos nao for potencia de 2 */
    pot2=num_process;
    while(((pot2%2) == 0) && pot2 > 1)
        pot2 /= 2;
    if(pot2 != 1){
        if(meu_ranque=0)
        printf("Por favor execute com número de processos potencia de 2 \n");
        MPI_Finalize();
        exit(0);
    }
    /* cada processo tem um valor diferente para a reducao */
    meu_valor = meu_ranque*num_process;
    reducao = meu_valor;
    /* realiza a troca de mensagem no padrao do algoritmo de "recursive doubling" */
    for(i=1; i<=(num_process/2); i+=i){
        if((meu_ranque/i)%2 == 0)
            destino = meu_ranque + i;
        else
            destino = meu_ranque - i;
    
        /* posta os envios e recepções em qualquer ordem */
        MPI_Isend(&reducao, cont, MPI_INT, destino, etiq, MPI_COMM_WORLD, &pedido_envia);
        MPI_Irecv(&recebido, cont, MPI_INT, destino, etiq, MPI_COMM_WORLD, &pedido_recebe);
        
        /* as rotinas de "MPI_Wait" asseguram que os dados já foram transmitidos e recebidos */ 
        MPI_Wait(&pedido_envia, &estado);
        MPI_Wait(&pedido_recebe, &estado);

        /* realiza operações de reducao com os dados recebidos */
        if(recebido > reducao)
            reducao = recebido;

        }
    
    printf("Meu valor = %d, reducao = %d \n", meu_valor, reducao);
    
    MPI_Finalize();
    return 0;
    
}