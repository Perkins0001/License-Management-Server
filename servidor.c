#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int semid,fdFIFO;
pid_t pid;
char* nombreFIFO;

void signalHandler(int sigNum){
    printf("ME MUERO DIOS MIO AAAAAAAAA\n");
    wait(0);
    semctl(semid,0,IPC_RMID);
    semctl(semid,1,IPC_RMID);
    close(fdFIFO);
    unlink(nombreFIFO);
    kill(pid,SIGINT);
    exit(1);
}

int main(int argc,char* argv[]){
    signal(SIGINT,signalHandler);
    key_t clave;
    int numLicencias=atoi(argv[2]);
    int ret;
    nombreFIFO = argv[3];

    clave=ftok("/tmp/",atoi(argv[1]));
    if(clave==-1){
        perror("ERROR CREANDO LA CLAVE");
        exit(EXIT_FAILURE);
    }

    ret = mkfifo(nombreFIFO,S_IFIFO | 0777);
    if(ret==-1){
        perror("ERROR CREANDO LA FIFO");
        exit(EXIT_FAILURE);
    }

    semid = semget(clave,2,IPC_CREAT | 0777);
    if(semid == -1){
        perror("ERROR CREANDO LOS SEMAFOROS");
        exit(EXIT_FAILURE);
    }
    semctl(semid,0,SETVAL,numLicencias);//Lo pongo tan verde como licencias haya
    semctl(semid,1,SETVAL,1);

    pid = fork();
    if(pid==-1){
        perror("ERROR CREANDO EL HIJO");
        exit(EXIT_FAILURE);
    }

    else if(pid == 0){//Hijo, va a ejecutar el logger
        int fdFIFO;
        printf("Soy el logger, voy a ejecutarme\n");
        fdFIFO = open(argv[3],O_RDWR);
        if(fdFIFO == -1){
            perror("ERROR AL ABRIR LA FIFO");
            exit(EXIT_FAILURE);
        }
        dup2(fdFIFO,0);
        close(fdFIFO);
        printf("Ejecuto el logger\n");
        if(argc==5){//Existe fichero
            execl("./logger","./logger",argv[4],NULL);
            perror("ERROR AL EJECUTAR EL LOGGER");
            exit(EXIT_FAILURE);
        }
        execl("./logger","./logger",NULL);//No hay fichero
        perror("ERROR AL EJECUTAR EL LOGGER");
        exit(EXIT_FAILURE);
    }
    else{//padre que actua de servidor
        printf("Soy el servidor, voy a esperar\n");
        wait(NULL);
    }
}
