#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <mpi.h>

int main(int argc, char *argv[]){
    int meu_ranque, dado=42, etiq=1, cont=1, completo=0;
    long trabalho=0;
    double inicio, t_retorno, t_completo;
    char *modo = "issend";

    MPI_Status estado;
    MPI_Request pedido;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &meu_ranque);

    if(argc > 1)
        modo = argv[1];

    if(meu_ranque == 0){
        inicio = MPI_Wtime();

        if(strcmp(modo, "ssend") == 0){
            MPI_Ssend(&dado, cont, MPI_INT, 1, etiq, MPI_COMM_WORLD);   /* fica preso aqui */
            completo = 1;
        }
        else if(strcmp(modo, "isend") == 0)
            MPI_Isend(&dado, cont, MPI_INT, 1, etiq, MPI_COMM_WORLD, &pedido);
        else
            MPI_Issend(&dado, cont, MPI_INT, 1, etiq, MPI_COMM_WORLD, &pedido);

        t_retorno = MPI_Wtime() - inicio;

        /* enquanto nao completa, faz trabalho util */
        while(!completo){
            MPI_Test(&pedido, &completo, &estado);
            if(!completo){
                Sleep(1);
                trabalho++;
            }
        }
        t_completo = MPI_Wtime() - inicio;

        printf("modo %-6s | retornou em %.3f s | completou em %.3f s | trabalho: %ld unidades\n",
               modo, t_retorno, t_completo, trabalho);
    }
    else if(meu_ranque == 1){
        Sleep(2000);   /* receptor ocupado: so chama o receive depois de 2 s */
        MPI_Recv(&dado, cont, MPI_INT, 0, etiq, MPI_COMM_WORLD, &estado);
    }

    MPI_Finalize();
    return 0;
}
