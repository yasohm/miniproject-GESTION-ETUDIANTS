#include <stdio.h>  // Gestion des E/S.
#include <stdlib.h> // Gestion de la mémoire, conversions et fonctions systèmes.
#include <string.h> // Gestion des chaînes de caractères.
#include "fonctions.h" 
#include "structs.h"

#define ME 30 /* max étudiant */
#define MN 5  /* max note */



int main(){
    int choix;
    int l = 0;
    Etudiant etudiants[ME];

    printf("=========================================\n");
    printf("   BIENVENUE DANS GESTION-ETUDIANTS\n");
    printf("   Par Yassin & Chahd - Version 1.1\n");
    printf("=========================================\n");

    load(&l, etudiants);
    printf("Nombre d'étudiants chargés: %d\n", l);
    printf("=========================================\n");
    printf("Pour commencer, veuillez choisir une option dans le menu ci-dessous.\n");
    printf("=========================================\n");

    while (1) {
        afficher_menu();

        printf("\nVotre choix (0 pour quitter): ");
        if (scanf("%d", &choix) != 1) {
            printf("Entrée invalide. Veuillez entrer un nombre.\n");
            while (getchar() != '\n'); 
            continue;
        }

        if (choix == 0) {
            printf("\nSauvegarde en cours...");
            save(l, etudiants); 
            printf("Merci d'avoir utilisé notre système. À bientôt!\n");
            break;
        }

        if (choix < 0 || choix > 9) {
            printf("Choix invalide. Essayez entre 0 et 9.\n");
        } else {
            gerer_choix(choix, etudiants, &l);
        }
        
        pause();
    }

    return 0;
}