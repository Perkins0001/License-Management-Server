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
#include <string.h>

int fdFIFO,semid,numLicencias;
char mensaje[100];
char str[5];

void signalHandler(int signalNumber){


    struct sembuf accion1; //preguntar licencias
    accion1.sem_num = 0;
    accion1.sem_op = -numLicencias;
    accion1.sem_flg = 0;

    struct sembuf accion2; //preguntar FIFO
    accion1.sem_num = 1;
    accion1.sem_op = -1;
    accion1.sem_flg = 0;

    struct sembuf accion3; //acabar FIFO
    accion1.sem_num = 1;
    accion1.sem_op = 1;
    accion1.sem_flg = 0;

    struct sembuf accion4; //acabar licencias
    accion1.sem_num = 0;
    accion1.sem_op = numLicencias;
    accion1.sem_flg = 0;


    semop(semid,&accion4,0);

    strcpy(mensaje,"Liberadas las ");
    sprintf(str,"%d",numLicencias);
    strcat(mensaje,str);
    strcat(mensaje," licencias previamente concedidas al proceso ");
    sprintf(str,"%d",getpid());
    strcat(mensaje,str);
    strcat(mensaje,"\n");

    semop(semid,&accion2,0);
    write(fdFIFO,mensaje,strlen(mensaje));
    close(fdFIFO);
    semop(semid,&accion3,0);

    semop(semid,&accion3,0);
    exit(0);
}

int main (int argc,char* argv[]){
    key_t clave;
    int periodo,result;

    printf("HOLAHOLA\n");

    numLicencias = atoi(argv[2]);

    periodo = atoi(argv[4]);
    printf("CREO TODO\n");
    clave = ftok("/tmp/",atoi(argv[1]));
    if(clave == -1){
        perror("ERROR AL CREAR LA CLAVE");
        exit(EXIT_FAILURE);
    }
    printf("CREO LA CLAVE\n");

    fdFIFO = open(argv[3],O_RDWR);
    if(fdFIFO == -1){
        perror("ERROR AL ABRIR LA FIFO");
        exit(EXIT_FAILURE);
    }
    printf("ME UNO A LA FIFO\n");


    struct sembuf accion1; //preguntar licencias
    accion1.sem_num = 0;
    accion1.sem_op = -numLicencias;
    accion1.sem_flg = 0;

    struct sembuf accion2; //preguntar FIFO
    accion1.sem_num = 1;
    accion1.sem_op = -1;
    accion1.sem_flg = 0;

    struct sembuf accion3; //acabar FIFO
    accion1.sem_num = 1;
    accion1.sem_op = 1;
    accion1.sem_flg = 0;

    struct sembuf accion4; //acabar licencias
    accion1.sem_num = 0;
    accion1.sem_op = numLicencias;
    accion1.sem_flg = 0;

    printf("ME UNO AL SEMAFORO Y ENTRO\n");
    semid = semget(clave,2,IPC_NOWAIT);//EL 0 ES EL DE LAS LICENCIAS, EL 1 EL DE LA FIFO
    if(semid == -1){
        perror("ERROR AL CREAR EL SEMAFORO");
        exit(EXIT_FAILURE);
    }
    semop(semid,&accion1,0);
    semop(semid,&accion2,0);

    strcpy(mensaje,"Concedidas ");
    strcat(mensaje,argv[2]);
    strcat(mensaje," licencias al proceso ");
    sprintf(str,"%d",getpid());
    strcat(mensaje,str);
    strcat(mensaje,"\n");

    printf("MANDANDO MENSAJE: %s\n",mensaje);

    write(fdFIFO,mensaje,strlen(mensaje) * sizeof(char));
    printf("BYTES: %d\n",result);

    sleep(1);
    semop(semid,&accion3,0);
    for(int j=0;j<=periodo - 1;j++){
        printf("A LAS LICENCIAS LLEVAN %d SEGUNDOS\n",j);
        sleep(1);
    }

    semop(semid,&accion4,0);

    strcpy(mensaje,"Liberadas las ");
    strcat(mensaje,argv[2]);
    strcat(mensaje," licencias previamente concedidas al proceso ");
    sprintf(str, "%d\n",getpid());
    strcat(mensaje,str);
    strcat(mensaje," \n");

    semop(semid,&accion2,0);
    printf("MANDANDO MENSAJE: %s\n",mensaje);
    result = write(fdFIFO,mensaje,strlen(mensaje) * sizeof(char));
    printf("BYTES: %d",result);
    close(fdFIFO);
    semop(semid,&accion3,0);

    exit(0);
}
