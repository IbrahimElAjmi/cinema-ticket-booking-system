#include <stdio.h>
#include <string.h>
#include "bib.h"



void addFilm();
void modifyFilm();
void deleteFilm();
void displayFilms();
void addReservation();
void displaySalesReport();
void displayMenu();
void gerer_film();

int main() {

    while(1){
        displayMenu();

        switch (choix) {
            case 1: gerer_film(); break;
            case 2: addReservation(); break;
            case 3: displayFilms(); break;
            case 4: displaySalesReport(); break;
            case 5: printf("Exiting program...\n"); goto end;
           
        }
    }
    end :
    return 0;
}





