#include <stdio.h>
#include <mpi.h>

#define NUM_PROCS_8

int main( int argc, char *argv[]){
    int meu_ranque, num_procs;
    int ranque_primos = -1, num_procs_primos = -1;
    int n = 7;

    /* processos com ranque primo */
    const int ranques[7] = {1, 2, 3, 5, 7, 11, 13};

    /* grupos dos comunicadores */
    MPI_Group grupo_global, grupo_primos;

    /* novo comunicador */
    MPI_Comm com_primos;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);
    if(num_procs < 14){
        printf("Erro:# de processos deve ser maior ou igual a 14\n");
        printf("Abortando programa...\n");
        MPI_Abort(MPI_COMM_WORLD,1);
    }

    /* constrói um grupo com os processos com ranqye primo */
    MPI_Comm_group(MPI_COMM_WORLD, &grupo_global);
    MPI_Group_incl(grupo_global, 7, ranques, &grupo_primos);

    /* cria novo comunicador*/
    MPI_Comm_create(MPI_COMM_WORLD, grupo_primos, & com_primos);

    /* se o ranque nao estiver no novo comunicador, esse valor sera o MPI_COMM_NULL */
    /* nao se poder usar MPI_COMM_NULL como parametro para MPI_Comm_rank ou MPI_Comm_size */

    if(MPI_COMM_NULL != com_primos){
        MPI_Comm_rank(com_primos, &ranque_primos);
        MPI_Comm_size(com_primos, &num_procs_primos);

        /* cada processo imprime o ranque antigo, o novo ranque e o numero de processos */
        printf("RANQUE/TAMANHO GLOBAL: %d/%d \t RANQUE/TAMANHO PRIMOS: %d/%d\n", meu_ranque, num_procs, ranque_primos, num_procs_primos);
        /* libera os grupos, comunicadores e termina o MPI */
    }

    MPI_Group_free(&grupo_global);
    MPI_Group_free(&grupo_primos);
    MPI_Finalize();
    return 0;
}