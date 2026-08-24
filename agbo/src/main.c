#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_VETOR 50
//nome 
//vetor de argumentos
//quantidade

typedef struct processos{
    char nome[50];
    char *vetArgs[50];
    int  quantidadeArgs;
    char *arquivoEntrada;
    char *arquivoSaida;
    int modo;

}processos;

typedef struct job{
    int jobID;
    pid_t pid;
    char nome[50];
    int status;
}job;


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

    job jobs[MAX_VETOR];
    int contadorJobs = 0;

    if(argc > 2){
        printf("Erro! Número de argumentos inválidos");

    }else{
        //INTERATIVO (Codar na hora)
        char entrada[256];

        FILE *arquivo = NULL;
        if(argv[1] != NULL){
            arquivo = fopen(argv[1],"r");
            if(arquivo == NULL){
                fprintf(stderr,"ERRO: workflowFile não existe ou não pode ser aberto\n");
                perror("fopen");
                return 1;
            }
        }

        while (1){

            if(argv[1] == NULL){
                printf("processfLow> ");
                fflush(stdout);

                if(fgets(entrada,sizeof(entrada),stdin) == NULL){
                    printf("\n");
                    break;
                }
                entrada[strcspn(entrada,"\n")] = '\0';
                
            }else{
                if(fgets(entrada,sizeof(entrada),arquivo) == NULL){
                    break;
                }
                entrada[strcspn(entrada,"\n")] = '\0';

                printf("%s\n",entrada);
                fflush(stdout);

            }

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
                    processos[contadorTasks].vetArgs[k] = strdup(vetorParsen[j]);
                    k++;
               }

                processos[contadorTasks].vetArgs[k] = NULL;
                processos[contadorTasks].quantidadeArgs = k;
                processos[contadorTasks].arquivoEntrada = NULL;
                processos[contadorTasks].arquivoSaida = NULL;
                processos[contadorTasks].modo = 0;

                contadorTasks++;

                
            }else if(strcmp(vetorParsen[0],"run") == 0){

                if(qtdArgs < 2){
                    fprintf(stderr,"ERRO: run <modo> <tarefa...>\n");
                    continue;
                }


                if(strcmp(vetorParsen[1],"sequential") == 0){

                    for(int i = 2; vetorParsen[i] != NULL; i++){

                        char *nomeTask = vetorParsen[i];
                        int indice = -1;

                        for(int j = 0;j < contadorTasks; j++){
        
                            if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                            }
                        }
                        
                        if(indice == -1){
                            fprintf(stderr, "ERRO: tarefa não '%s' nao encontrada\n", nomeTask);
                            continue;
                        }

                        pid_t pid = fork();
        
                        if(pid < 0){
                            fprintf(stderr,"ERRO: o fork falhou\n");
                            continue;


                        }else if(pid == 0){
                            if(processos[indice].arquivoEntrada != NULL){
                                int fd = -1;
                                fd = open(processos[indice].arquivoEntrada,O_RDONLY);
                                if(fd < 0){
                                    fprintf(stderr,"ERRO: open(); deu erro\n");
                                    perror("open: ");
                                    exit(1);
                                }
                                dup2(fd,0);
                                close(fd);
                            }

                            if(processos[indice].arquivoSaida != NULL){
                                if(processos[indice].modo == 1){
                                    int fd = -1;
                                    fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_APPEND, 0644);
                                    if(fd < 0){
                                        fprintf(stderr,"ERRO: open(); deu erro\n");
                                        perror("open: ");
                                        exit(1);
                                    }
                                    dup2(fd,1);
                                    close(fd);
                                }else{
                                    int fd;
                                    fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_TRUNC, 0644);
                                    if(fd < 0){
                                        fprintf(stderr,"ERRO: open(); deu erro\n");
                                        perror("open: ");
                                        exit(1);
                                    }
                                    dup2(fd,1);
                                    close(fd);
                                }
                                
                            }
                            execvp(processos[indice].vetArgs[0], processos[indice].vetArgs);
                            fprintf(stderr,"ERRO: O execvp falhou\n");
                            perror("execvp: \n");
                            exit(1);
                        }else{
                            int status;
                            waitpid(pid,&status,0);
                        } 
                    }

                } else if(strcmp(vetorParsen[1],"parallel") == 0){

                    pid_t listaPids[MAX_VETOR];
                    int qtdPids = 0;

                    for(int i = 2; vetorParsen[i] != NULL; i++){
                        char *nomeTask = vetorParsen[i];
                        int indice = -1;

                        for(int j = 0; j < contadorTasks; j++){
                            if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                            }
                        }
                        
                        if(indice == -1){
                            fprintf(stderr, "ERRO: tarefa não '%s' nao encontrada\n", nomeTask);
                            continue;
                        }

                        pid_t pid = fork();
        
                        if(pid < 0){
                            fprintf(stderr,"ERRO: o fork falhou\n");
                            continue;


                        }else if(pid == 0){
                            if(processos[indice].arquivoEntrada != NULL){
                                int fd = -1;
                                fd = open(processos[indice].arquivoEntrada,O_RDONLY);
                                if(fd < 0){
                                    fprintf(stderr,"ERRO: open(); deu erro\n");
                                    perror("open: ");
                                    exit(1);
                                }
                                dup2(fd,0);
                                close(fd);
                            }


                            if(processos[indice].arquivoSaida != NULL){
                                if(processos[indice].modo == 1){
                                    int fd = -1;
                                    fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_APPEND, 0644);
                                    if(fd < 0){
                                        fprintf(stderr,"ERRO: open(); deu erro\n");
                                        perror("open: ");
                                        exit(1);
                                    }
                                    dup2(fd,1);
                                    close(fd);
                                }else{
                                    int fd;
                                    fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_TRUNC, 0644);
                                    if(fd < 0){
                                        fprintf(stderr,"ERRO: open(); deu erro\n");
                                        perror("open: ");
                                        exit(1);
                                    }
                                    dup2(fd,1);
                                    close(fd);
                                }
                                
                            }

                            execvp(processos[indice].vetArgs[0], processos[indice].vetArgs);
                            fprintf(stderr,"O execvp falhou\n");
                            perror("execvp: \n");
                            exit(1);
                        }else{
                            listaPids[qtdPids] = pid;
                            qtdPids++;
                        } 
                    }

                    for(int i = 0; i < qtdPids; i++){

                        int status;
                        waitpid(listaPids[i],&status,0);
                    }


                }else if(strcmp(vetorParsen[1],"pipe") == 0){


                    pid_t listaPids[MAX_VETOR];
                    int qtdPids = 0;

                    int qtdPipes = qtdArgs - 3;
                    int pipes[MAX_VETOR][2];

                    for(int i = 0; i < qtdPipes; i++){
                        if(pipe(pipes[i]) == -1){
                            fprintf(stderr,"ERRO: erro no pipe!\n");
                            perror("pipe: ");
                            exit(1);
                        }

                    }

                    for(int i = 2; vetorParsen[i] != NULL; i++){
                        char *nomeTask = vetorParsen[i];
                        int indice = -1;
                        int primeiraTask = 0;
                        int ultimaTask = 0;
                        
                        if(i == 2){
                            primeiraTask = 1;
                        }
                        if(vetorParsen[i+1] == NULL){
                            ultimaTask = 1;
                        }


                        for(int j = 0; j < contadorTasks; j++){
                            if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                            }
                        }
                        
                        if(indice == -1){
                            fprintf(stderr, "ERRO: tarefa não '%s' nao encontrada\n", nomeTask);
                            continue;
                        }

                        pid_t pid = fork();
        
                        if(pid < 0){
                            fprintf(stderr,"ERRO: o fork falhou\n");
                            continue;


                        }else if(pid == 0){

                            if(primeiraTask == 0){
                                dup2(pipes[i-3][0],0);

                            }
                            if(ultimaTask == 0){
                                dup2(pipes[i-2][1],1);

                            }

                            for(int k = 0; k < qtdPipes; k++){
                                close(pipes[k][0]);
                                close(pipes[k][1]);
                            }

                            execvp(processos[indice].vetArgs[0], processos[indice].vetArgs);
                            fprintf(stderr,"O execvp falhou\n");
                            perror("execvp: \n");
                            exit(1);
                        }else{
                            listaPids[qtdPids] = pid;
                            qtdPids++;
                        } 
                    }

                    for(int k = 0; k < qtdPipes; k++){
                        close(pipes[k][0]);
                        close(pipes[k][1]);
                    }

                    for(int i = 0; i < qtdPids; i++){

                        int status;
                        waitpid(listaPids[i],&status,0);
                        
                    }
                    
                }else {
                    //run task
                    char *nomeTask = vetorParsen[1];
                    int indice = -1;

                    for(int j = 0;j < contadorTasks; j++){
        
                        if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                        }
                    }
                        
                    if(indice == -1){
                        fprintf(stderr, "ERRO: tarefa não '%s' nao encontrada\n", nomeTask);
                        continue;
                    }

                    pid_t pid = fork();

                    if(pid < 0){
                        fprintf(stderr,"ERRO: o fork falhou\n");
                        continue;

                    }else if(pid == 0){
                        if(processos[indice].arquivoEntrada != NULL){
                            int fd = -1;
                            fd = open(processos[indice].arquivoEntrada,O_RDONLY);
                            if(fd < 0){
                                fprintf(stderr,"ERRO: open(); deu erro\n");
                                perror("open: ");
                                exit(1);
                            }
                            dup2(fd,0);
                            close(fd);
                        }

                        if(processos[indice].arquivoSaida != NULL){
                            if(processos[indice].modo == 1){
                                int fd = -1;
                                fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_APPEND,0644);
                                if(fd < 0){
                                fprintf(stderr,"ERRO: open(); deu erro\n");
                                perror("open: ");
                                exit(1);
                                }
                                dup2(fd,1);
                                close(fd);
                            }else{
                                int fd = -1;
                                fd = open(processos[indice].arquivoSaida,O_WRONLY | O_CREAT | O_TRUNC, 0644);
                                if(fd < 0){
                                    fprintf(stderr,"ERRO: open(); deu erro\n");
                                    perror("open: ");
                                    exit(1);
                                }
                                dup2(fd,1);
                                close(fd);
                            }
                        }
                        execvp(processos[indice].vetArgs[0],processos[indice].vetArgs);
                        fprintf(stderr,"ERRO: O execvp falhou\n");
                        perror("execvp: \n");
                        exit(1);
                    }else{
                        int status;
                        waitpid(pid,&status,0);
                    }

                }

            } else if(strcmp(vetorParsen[0], "input") == 0){

                // input <tarefa> <arquivo>
                if(qtdArgs < 3){
                    fprintf(stderr,"ERRO: <input> <nome da task> <nome do arquivo> \n");
                    continue;
                }

                char *nomeTask = vetorParsen[1];
                int indice = -1;



                for(int j = 0;j < contadorTasks; j++){
                    if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                    }
                }

                if(indice == -1){
                    fprintf(stderr,"ERRO: tarefa não encontrada\n");
                    continue;
                }

                processos[indice].arquivoEntrada = strdup(vetorParsen[2]);


            }else if(strcmp(vetorParsen[0], "output") == 0){

                
                // input <tarefa> <arquivo>
                if(qtdArgs < 3){
                    fprintf(stderr,"ERRO: <input> <nome da task> <nome do arquivo> \n");
                    continue;
                }

                char *nomeTask = vetorParsen[1];
                int indice = -1;



                for(int j = 0;j < contadorTasks; j++){
                    if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                    }
                }

                if(indice == -1){
                    fprintf(stderr,"ERRO: tarefa não encontrada\n");
                    continue;
                }

                processos[indice].arquivoSaida = strdup(vetorParsen[2]);
                processos[indice].modo = 0;



            }else if(strcmp(vetorParsen[0], "append") == 0){

                // input <tarefa> <arquivo>
                if(qtdArgs < 3){
                    fprintf(stderr,"ERRO: <input> <nome da task> <nome do arquivo> \n");
                    continue;
                }

                char *nomeTask = vetorParsen[1];
                int indice = -1;



                for(int j = 0;j < contadorTasks; j++){
                    if(strcmp(processos[j].nome,nomeTask) == 0){
                                indice = j;
                    }
                }

                if(indice == -1){
                    fprintf(stderr,"ERRO: tarefa não encontrada\n");
                    continue;
                }

                processos[indice].arquivoSaida = strdup(vetorParsen[2]);
                processos[indice].modo = 1;
                

            }else if(strcmp(vetorParsen[0], "workdir") == 0){

                if(qtdArgs < 2){
                    fprintf(stderr,"ERRO: <workdir> <novo diretorio>\n");
                    continue;
                }

                int resultado = chdir(vetorParsen[1]);

                if(resultado < 0){
                    fprintf(stderr,"ERRO: Diretorio nao encontrado\n");
                    perror("chdir");
                    continue;
                }

                
            }else if(strcmp(vetorParsen[0], "start") == 0){

                if(qtdArgs < 2){
                    fprintf(stderr,"ERRO: <start> <task>");
                    continue;
                }

                char *nomeTask = vetorParsen[1];
                int indice = -1;

                for(int j = 0; j < contadorTasks; j++){
                    if(strcmp(processos[j].nome,nomeTask) == 0){
                        indice = j;
                    }
                }
                        
                if(indice == -1){
                    fprintf(stderr, "ERRO: tarefa não '%s' nao encontrada\n", nomeTask);
                    continue;
                }

                pid_t pid = fork();

                if(pid < 0){
                    fprintf(stderr,"ERRO: o fork falhou\n");
                    continue;

                }else if(pid == 0){
                    execvp(processos[indice].vetArgs[0], processos[indice].vetArgs);
                    fprintf(stderr,"O execvp falhou\n");
                    perror("execvp: \n");
                    exit(1);

                }else{
                    strcpy(jobs[contadorJobs].nome, nomeTask);
                    jobs[contadorJobs].jobID = contadorJobs + 1 ;
                    jobs[contadorJobs].pid = pid;
                    jobs[contadorJobs].status = 0;
                    printf("[%d] %d\n",jobs[contadorJobs].jobID,jobs[contadorJobs].pid);
                    contadorJobs++;

                }   


            }else if(strcmp(vetorParsen[0], "jobs") == 0){
                for(int i = 0; i < contadorJobs; i++){
                    printf("[%d] %d %s %d\n",jobs[i].jobID,jobs[i].pid,jobs[i].nome,jobs[i].status);
                }

            }else if(strcmp(vetorParsen[0], "wait") == 0){

                if(qtdArgs < 2){
                    fprintf(stderr,"ERRO: <wait> <pid>\n");
                    continue;
                }

                int jobID = atoi(vetorParsen[1]);
                int indice = -1;

                for(int i = 0; i< contadorJobs; i++){
                    if(jobs[i].jobID == jobID){
                        indice = i;
                    }
                }

                if(indice == -1){
                    fprintf(stderr,"ERRO: jobID nao encontrado\n");
                    continue;
                }
                
                int status;
                waitpid(jobs[indice].pid,&status,0);

            }else{
                printf("ERRO: comando não encontrado \n");
                continue;
            }

        }
        
        

    }
    
    return 0;
}