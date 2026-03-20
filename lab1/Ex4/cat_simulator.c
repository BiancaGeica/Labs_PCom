#include <fcntl.h> //biblioteca pentru fisiere (file control), contine open(), O_RDONLY, etc.
#include <unistd.h> //(unix standard) cel mai important header pentru lucrul la nivel de sistem, contine read(), write(), close(), STDOUT_FILENO (care are valoarea 1 si reprezinta ecranul)
#include <stdio.h> //pe langa printf() si fopen() contine si perror() care arata texte clare cand crapa
#include <errno.h> //ofera acces la errno, variabila in care sistemul salveaza codul de eroare al ultimei erori aparute
#include <stdlib.h> //contine exit() sau exit(EXIT_FAILURE)

int main(int argc, char *argv[]){ //argc=arguments counter, numarul de arguimente introduse la executarea programului in linia de comanda, argv=arguments vector, lista de argumente propriu-zise introduse, argv[0]=numele executabilului
    if (argc != 2){ //intai verificam daca am primit ca parametru fisierul din care vrem sa citim
        exit(EXIT_FAILURE); //in cazul in care nu l-am primit, terminam programul, 
    }
    //ALTFEL, daca avem un fisier din care sa citim, continuam
    int fd = open(argv[1], O_RDONLY); //deschidem fisierul si stocam ce returneaza open intr-un file descriptor
    if (fd < 0) { //daca fd este mai mic decat 0, inseamna ca ceva nu a mers bine si fisierul nu s-a deschis
        exit(EXIT_FAILURE); //terminam programul in situatia in care nu am putut deschide fisierul
    }
    //daca fisierul a mers deschis, trebuie sa facem treaba lui fprintf care initial stoca datele din fisier intr-un buffer
    
    //nu stim cate date avem de citit, asa ca luam un buffer pe post de recipient, introducem date in el
    //daca se umple, "varsam" datele din el pe ecran, apoi continuam sa citim si sa afisam datele pana terminam de afisat
    
    char* buffer = (char*) malloc(1024 * sizeof(char)); //alocam memorie pentru buffer, nu este neaparat, putem lua si un vector pentru ca stim cat de mare vrem sa fie "recipientul"
    if (buffer == NULL) { //verificam daca s-a alocat memorie pentru buffer
        exit(EXIT_FAILURE); //daca ceva nu a mers bine, iesim
    }

    //daca am ajuns aici inseamna ca avem si buffer-ul in care sa citim informatiile

    while (1) { //bucla infinita, iesim din ea cand terminam de citit din fisier
        //int fd_read = read(argv[1], buffer, 10); //read nu stie sa caute fisiere dupa nume, intai trebuie sa deschidem fisierul si sa ii dam lui read fd-ul returnat de open
        int fd_read = read(fd, buffer, 1024); //fd-ul fisierului din care citim, buffer-ul in care citim, cati bytes citim
                                              //numarul de bytes al bufferului este invers proportional cu numarul de syscalluri
        //fd_read ne spune cati bytes s-au citit din fisier
        //daca fd_read == 0 am ajuns la end of file

        if (fd_read < 0) { //s-a produs o eroare la citire
            exit(EXIT_FAILURE);
        }
        else if (fd_read > 0){
            write(STDOUT_FILENO, buffer, fd_read); //unde afisam, de unde afisam, cati bytes afisam
        }
        else {
            //exit(EXIT_SUCCESS); //daca am ajuns la end of file inseamna ca am terminat de afisat din fisier
            break; //daca ii dam exit nu mai ajunge sa elibereze memoria bufferului
        }
    }

    free(buffer); //eliberam memoria alocata buffer-ului
    return 0; //victorieee, totul s-a terminat cu bine
}