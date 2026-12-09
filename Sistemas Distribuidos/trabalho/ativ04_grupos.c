/*
Aqui eu usei o MPI_Group_intersection e o MPI_Group_difference
grupo01 = { 0, 2, 4, 6, 7, 8 }
grupo02 = { 1, 3, 4, 5, 7, 9 }
Como o maior rank e 9, tem que rodar com 10 processos: mpiexec -n 10 ativ04_grupos.exe
*/
#include <stdio.h>
#include "mpi.h"

#define NUM_PROCS 10

/*
Essa funcao é pra mostrar quem ta dentro de cada grupo
Dentro de um novo grupo os ranks comecam no 0 de novo, entao uso o MPI_Group_translate_ranks pra voltar pro rank original do MPI_COMM_WORLD e conseguir bater com o enunciado
*/
void mostra_grupo(char *nome, MPI_Group grupo, MPI_Group grupo_global) {
    int tamanho;
    int ranks_grupo[NUM_PROCS], ranks_global[NUM_PROCS];

    MPI_Group_size(grupo, &tamanho);

    // monta a lista 0, 1, 2... do grupo e traduz tudo de uma vez
    for (int i = 0; i < tamanho; i++)
        ranks_grupo[i] = i;
    MPI_Group_translate_ranks(grupo, tamanho, ranks_grupo, grupo_global, ranks_global);

    printf("%-22s = { ", nome);
    for (int i = 0; i < tamanho; i++)
        printf("%d ", ranks_global[i]);
    printf("}  (tamanho %d)\n", tamanho);
}

int main(int argc, char *argv[]) {
    int meu_ranque, num_procs;
    int ranques1[6] = {0, 2, 4, 6, 7, 8};
    int ranques2[6] = {1, 3, 4, 5, 7, 9};
    int r_inter, r_dif12, r_dif21;

    MPI_Group grupo_global, grupo01, grupo02;
    MPI_Group grupo_inter, grupo_dif12, grupo_dif21;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);
    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    /*
    Checagem porque com menos de 10 processos os ranks 8 e 9 nem existem e o MPI_Group_incl da erro. Melhor avisar e sair do que quebrar
    */
    if (num_procs != NUM_PROCS) {
        if (meu_ranque == 0)
            printf("Execute com %d processos. Terminando.\n", NUM_PROCS);
        MPI_Finalize();
        return 1;
    }

    // primeiro pega o grupo com todo mundo e a partir dele monta os dois grupos do enunciado
    MPI_Comm_group(MPI_COMM_WORLD, &grupo_global);
    MPI_Group_incl(grupo_global, 6, ranques1, &grupo01);
    MPI_Group_incl(grupo_global, 6, ranques2, &grupo02);

    // intersecao: quem ta nos dois grupos 
    MPI_Group_intersection(grupo01, grupo02, &grupo_inter);

    // grupo01 - grupo02: quem ta no 01 e nao ta no 02 
    MPI_Group_difference(grupo01, grupo02, &grupo_dif12);

    // grupo02 - grupo01: inverti a ordem pra ver que muda
    MPI_Group_difference(grupo02, grupo01, &grupo_dif21);

    // so o rank 0 mostra os grupos, senaao a lista ia aparecer 10 vezes
    if (meu_ranque == 0) {
        mostra_grupo("grupo01", grupo01, grupo_global);
        mostra_grupo("grupo02", grupo02, grupo_global);
        mostra_grupo("intersecao", grupo_inter, grupo_global);
        mostra_grupo("diferenca 01 - 02", grupo_dif12, grupo_global);
        mostra_grupo("diferenca 02 - 01", grupo_dif21, grupo_global);
        printf("\n");
        fflush(stdout); // forca a saida 
    }

    // a barreira segura os outros ate o rank 0 terminar de imprimir
    MPI_Barrier(MPI_COMM_WORLD);

    /*
    Agora cada processo mostra o seu ranque dentro de cada grupo novo
    Se o processo nao ta no grupo o MPI devolve MPI_UNDEFINED, ai troquei por -1 so pra ficar mais facil de ler na tela
    */
    MPI_Group_rank(grupo_inter, &r_inter);
    MPI_Group_rank(grupo_dif12, &r_dif12);
    MPI_Group_rank(grupo_dif21, &r_dif21);

    printf("Processo %d -> intersecao: %2d | dif 01-02: %2d | dif 02-01: %2d\n",
           meu_ranque,
           r_inter == MPI_UNDEFINED ? -1 : r_inter,
           r_dif12 == MPI_UNDEFINED ? -1 : r_dif12,
           r_dif21 == MPI_UNDEFINED ? -1 : r_dif21);

    // libera todos os grupos antes de fechar o MPI
    MPI_Group_free(&grupo_dif21);
    MPI_Group_free(&grupo_dif12);
    MPI_Group_free(&grupo_inter);
    MPI_Group_free(&grupo02);
    MPI_Group_free(&grupo01);
    MPI_Group_free(&grupo_global);
    MPI_Finalize();
    return 0;
}
