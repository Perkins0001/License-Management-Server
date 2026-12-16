#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <stdbool.h>

int f,cont,original_stdout;
char cierre[50];
bool terminar,pantalla;

void signalHandler(int signum){
    fflush(stdout);
    if(!pantalla){
        dup2(original_stdout, fileno(stdout));
        close(f);
    }
    printf("Recibido SIGINT\n");
    printf("Registradas %d peticiones en %s\n",cont,cierre);
    exit(0);
}
int main(int argc,char* argv[]){
    int tamañoLeido;
    signal(SIGINT,signalHandler);
    char mensaje[100];
    strcpy(cierre,"pantalla");
    terminar = false;
    pantalla = true;


    if(argc > 1){
        pantalla = false;
        original_stdout = dup(fileno(stdout));
        strcpy(cierre,"el fichero ");
        strcat(cierre,argv[1]);
        f = open(argv[1],O_WRONLY);
        if(f==-1){
            perror("NO SE PUDO ABRIR EL ARCHIVO");
            exit(EXIT_FAILURE);
        }
        dup2(f,1);
    }


    cont = 0;
    while(1){
        while((tamañoLeido = read(STDIN_FILENO,mensaje,sizeof(mensaje))) > 0){
            mensaje[tamañoLeido] ='\0';
            cont = cont+1;
            printf("MENSAJE RECIBIDO: %s",mensaje);
        }
    }
}
