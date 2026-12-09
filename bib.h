#ifndef main_H
#define main_H
#include <stdio.h>
#include <string.h>

void addFilm();
void modifyFilm();
void deleteFilm();
void displayFilms();
void addReservation();
void displaySalesReport();
void displayMenu();
void geree_film();


typedef struct {
    char numero_de_filme[20];
    char titre[20];
    char genre[20];
    int duree;
    float prix_du_billet;
    int nombre_total_de_places;
} film;

typedef struct {
    char numero_film[20];
    char nom_du_client[20];
    int nombre_de_places_reservees;
    float montant_total;
} Reservation;



//Declaration general 

int nbrfilms = 0,nbrrese = 0;
int choix, g_choix, n = 0, i, r, places_disponible[100], j, rapp;
float montant;
film F[100];
Reservation R[100];



void displayMenu() {
   printf("╔════════════════════════════════════════════════╗\n");
    printf("║          \033[1;33m   MENU PRINCIPAL   \033[0m          \n"); 
    printf("║                                                \n");
    printf("║\033[1;35m1.\033[0m \033[1;36mGérer les films\033[0m              \n");  
    printf("║\033[1;35m2.\033[0m \033[1;36mRéserver des places\033[0m           \n");  
    printf("║\033[1;35m3.\033[0m \033[1;36mAfficher les films à l’affiche\033[0m \n");  
    printf("║\033[1;35m4.\033[0m \033[1;36mGénérer un rapport des ventes\033[0m \n");  
    printf("║\033[1;35m5.\033[0m \033[1;31mQuitter\033[0m                    \n"); 
    printf("╚════════════════════════════════════════════════╝\n");
    printf("\033[1;33mEntrez votre choix : \033[0m");
    scanf("%d", &choix);
}
void gerer_film() {
        printf("\n\033[1;34m--- GÉRER LES FILMS ---\033[0m\n");
        printf("\033[1;36m1.\033[0m Ajouter les films\n");
        printf("\033[1;36m2.\033[0m Modifier les films \n");
        printf("\033[1;36m3.\033[0m Supprimer les films \n");
        printf("\033[1;36m4.\033[0m Retourner à l'arrière\n");
        printf("\033[1;33mEntrez votre choix : \033[0m"); 
        scanf("%d", &g_choix);

        switch(g_choix) {
            case 1:
            addFilm();break;
            case 2:
            modifyFilm();break;
            case 3:
            deleteFilm();break;
            
        }

}

void addFilm(){
    if(nbrfilms >=100){
        printf("Film list is full! Cannot add more films.\n");
        return;
    }
    start:
    printf("Numero de film : ");scanf("%s",F[nbrfilms].numero_de_filme);getchar();
    for (int i=0;i<nbrfilms;i++) {
        if (strcmp(F[nbrfilms].numero_de_filme,F[i].numero_de_filme)==0) {
            printf("ce numero deja existe : \n");
            goto start;
        }
    }
    printf("Titre : ");fgets(F[nbrfilms].titre, 20, stdin);
    F[nbrfilms].titre[strcspn(F[nbrfilms].titre, "\n")] = '\0';
    printf("Genre : ");fgets(F[nbrfilms].genre, 20, stdin);
    F[nbrfilms].genre[strcspn(F[nbrfilms].genre, "\n")] = '\0';
    printf("Duree (en minutes) : ");scanf("%d", &F[nbrfilms].duree);
    printf("Prix du billet : ");scanf("%f", &F[nbrfilms].prix_du_billet);
    printf("Nombre total de places : ");scanf("%d", &F[nbrfilms].nombre_total_de_places);
    getchar(); 
    printf(">> Films ajoutes avec succes !!!!!\n");
    nbrfilms++;
 }
  void deleteFilm(){
            char filmNumber[10];
            int trouve = 0;
            printf("Entrer le numero de film pour supprimer: ");
            scanf("%s", filmNumber);
            for (int i = 0; i < nbrfilms; i++) {
                if (strcmp(F[i].numero_de_filme,filmNumber)==0) {
                    trouve = 1;

                    for (int j = i; j < nbrfilms - 1; j++) {
                        F[j] = F[j + 1];
                    }
                    nbrfilms--;
                    printf("Le filme %s a ete supprimee avec succes.\n", filmNumber);
                    break;
                }
            }
            if (trouve==0) {
                printf("Le filme avec le numero %s n'a pas ete trouvee.\n", filmNumber);
            }
            }
void modifyFilm() {
    char filmNumber[10];
    int found = 0;

    printf("Entrer le numero de filme pour modifier : ");
    scanf("%s", filmNumber);

    for (int i = 0; i < nbrfilms; i++) {
        if (strcmp(F[i].numero_de_filme, filmNumber) == 0) {
            found = 1;
            printf("entrer les nouvelles informations : \n");

            printf("Enter un nouvelle titre: ");scanf("%s", F[i].titre);getchar();

            printf(" un nouvelle genre: ");scanf("%s", F[i].genre);getchar();

            printf(" une nouvelle duree: ");scanf("%d", &F[i].duree);getchar();

            printf(" un nouvelle prix de billet: ");scanf("%f", &F[i].prix_du_billet);getchar();

            printf(" un nouvelle nombres de places: ");scanf("%d", &F[i].nombre_total_de_places);

            printf("Film modified successfully!!!\n");
            return;
        }
    }

    if (!found) {
        printf("Film with number %s not found!\n", filmNumber);
    }
} 

void addReservation() {
    if (nbrfilms==0) {
        printf("aucune film disponible !!!!\n\n");
        goto end;
        
    }
    if (nbrrese >= 100) {
        printf("Reservation list is full!\n");
    }
     printf("\n--- RESERVATION ---\n");
               
                    printf("Numero de film : ");scanf("%s",R[nbrrese].numero_film);
                    for (int i=0;i<nbrfilms;i++) {
                        if (strcmp(R[nbrrese].numero_film,F[i].numero_de_filme)==0) {
                            goto body;
                        }

                    } 
                    printf("aucune filme avec ce numero !!!!\n\n");
                    goto end;
                    body :
                    printf("Nom du client : ");scanf("%s",R[nbrrese].nom_du_client);
                    printf("Nombre de places reservees : ");
                    scanf("%d", &R[nbrrese].nombre_de_places_reservees);
                    getchar(); 

                    montant = 0;
                    for (j = 0; j < nbrfilms; j++) {
                        if (strcmp(R[nbrrese].numero_film, F[j].numero_de_filme) == 0){
                            montant = R[nbrrese].nombre_de_places_reservees * F[j].prix_du_billet;
                            break;
                        }
                    }
                    R[nbrrese].montant_total = montant;
                    printf("Montant total : %.2f MAD\n", montant);
                
                printf(">> Reservations effectuees avec succes !\n");
                nbrrese++;
                
                end:
                return;
}                





void displayFilms() {
    if (nbrfilms == 0) {
        printf("No films available!\n");
    }
    printf("\n===== Films List =====\n");
    for (int i = 0; i < nbrfilms; i++) {
        printf("numero_de_filme: %s | titre: %s | genre: %s | duree: %d mins | prix_du_billet: %.2f | Seats: %d/%d\n",
     F[i].numero_de_filme, F[i].titre, F[i].genre, F[i].duree,
               F[i].prix_du_billet, R[i].nombre_de_places_reservees, F[i].nombre_total_de_places);
    }
}

void displaySalesReport() {
                float prix_total = 0;
                printf("\n--- RAPPORT DES VENTES ---\n");
                for (int i = 0; i < nbrfilms; i++) {
                    float total_ventes = 0;
                    for (j = 0; j < nbrrese; j++) {
                        if (strcmp(F[i].numero_de_filme, R[j].numero_film) == 0) {
                            total_ventes += R[j].montant_total;
                        }
                    }
                    printf("Film : %s | Total des ventes : %.2f MAD\n", F[i].titre, total_ventes);
                    prix_total += total_ventes;
                }
                printf("Total general des ventes : %.2f MAD\n", prix_total);
                
 }

#endif