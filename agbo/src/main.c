#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VETOR 50
//nome 
//vetor de argumentos
//quantidade

typedef struct processos{
    char nome[50];
    char *vetArgs[50];
    int  quantidadeArgs;

}processos;


int parse_entrada(char *entrada, char *vetorParsen[]){

    int contador = 0;

    char *tok = strtok(entrada," ");

    while(tok != NULL){
        vetorParsen[contador] = tok;
        contador++;
        tok = strtok(NULL, " ");
    }
    vetorParsen[contador] = NULL;
    return contador;
}

int main(int argc, char *argv[]) {

    processos processos[100];
    int contadorTasks = 0;

    if(argc > 2){
        printf("Erro! Número de argumentos inválidos");
    }else if(argc == 2){
        //WORKFLOW (rodar o meu teste.pf)

    }else{
        //INTERATIVO (Codar na hora)
        char entrada[50];
        while (1){
            printf("processfLow> ");
            fgets(entrada,sizeof(entrada),stdin);
            entrada[strcspn(entrada,"\n")] = '\0';

            char *vetorParsen[MAX_VETOR];
            int qtdArgs = parse_entrada(entrada,vetorParsen);

            if(qtdArgs == 0){
                continue;
            }

            if(strcmp(vetorParsen[0],"exit") == 0){
                break;

            }else if(strcmp(vetorParsen[0], "task") == 0){

                if (qtdArgs < 3){
                    fprintf(stderr, "ERRO: uso: task nome programa [args...]\n");
                    continue;
                }

                strcpy(processos[contadorTasks].nome,vetorParsen[1]);

                int k = 0;
                for(int j = 2; j < qtdArgs; j++){
                    strcpy(processos[contadorTasks].vetArgs[k],vetorParsen[j]);
                    k++;
               }

                processos[contadorTasks].vetArgs[k] = NULL;
                processos[contadorTasks].quantidadeArgs = k;

                contadorTasks++;

                
            }else if(strcmp(vetorParsen[0],"run") == 0){

            }else if(strcmp(vetorParsen[0], "input") == 0){

            }else if(strcmp(vetorParsen[0], "output") == 0){

            }else if(strcmp(vetorParsen[0], "append") == 0){
                
            }else if(strcmp(vetorParsen[0], "workdir") == 0){
                
            }else if(strcmp(vetorParsen[0], "start") == 0){
                
            }else{
                printf("ERRO: comando não encontrado");
            }

        }
        
        

    }
    
    return 0;
}