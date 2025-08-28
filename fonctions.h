#ifndef FONCTIONS_H
#define FONCTIONS_H
#include "structs.h"
#define ME 30
#define MN 5

void pause();
void afficher_menu();
void gerer_choix(int choix, Etudiant etudiants[], int *l);
void scan_moy(int x, Etudiant etudiants[]);
void calculer_mention(Etudiant *etudiant);
void afficher_etudiants(Etudiant etudiants[], int l);
void search_etudiant(Etudiant etudiants[], int l);
void modifier_etudiant(Etudiant etudiants[], int l);
void afficher_etudiant(Etudiant etudiant);
void load(int *l, Etudiant etudiants[]);
void save(int l, Etudiant etudiants[]);
#endif