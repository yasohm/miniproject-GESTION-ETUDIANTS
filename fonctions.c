#include "fonctions.h"
#include "structs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//by yassine benhaida
//#include <bool.h>

#define Me 30
#define MN 5

void pause() {
    printf("\nAppuyez sur Entrée pour continuer...");
    getchar();
    getchar();
}

void scan_moy(int x, Etudiant etudiants[]) {
    float sum = 0;
    for (int n = 0; n < MN; n++) {
        printf("Entrez la note %d de l'étudiant %d: ", n + 1, x + 1);
        scanf("%f", &etudiants[x].notes[n]);
        if (etudiants[x].notes[n] < 0 || etudiants[x].notes[n] > 20) {
            printf("La note doit être entre 0 et 20.\n");
            n--;
            continue;
        }
        sum += etudiants[x].notes[n];
    }
    etudiants[x].moyenne = sum / MN;
}

void calculer_mention(Etudiant *etudiant) {
    if (etudiant->moyenne >= 16) {
        strcpy(etudiant->mention, "Très Bien");
    } else if (etudiant->moyenne >= 14) {
        strcpy(etudiant->mention, "Bien");
    } else if (etudiant->moyenne >= 12) {
        strcpy(etudiant->mention, "Assez Bien");
    } else if (etudiant->moyenne >= 10) {
        strcpy(etudiant->mention, "Passable");
    } else {
        strcpy(etudiant->mention, "Insuffisant");
    }
}

void afficher_etudiants(Etudiant etudiants[], int l) {
    if (l == 0) {
        printf("La liste des étudiants est vide.\n");
        return;
    }
    printf("\nListe des étudiants:\n");
    printf("====================\n");
    for (int i = 0; i < l; i++) {
        printf("Nom: %s\n", etudiants[i].nom);
        for (int j = 0; j < MN; j++) {
            printf("la note %d : %.2f \n",j+1, etudiants[i].notes[j]);
        }
        printf("\nMoyenne: %.2f\n", etudiants[i].moyenne);
        printf("Mention: %s\n", etudiants[i].mention);
        printf("--------------------\n");
    }
}

void save(int l, Etudiant etudiants[]) {
    FILE *file = fopen("etudiants.txt", "w");
    if (file == NULL) {
        printf("Erreur lors de l'ouverture du fichier pour sauvegarde.\n");
        return;
    }

    fprintf(file, "%d\n", l);

    for (int i = 0; i < l; i++) {
        fprintf(file, "%s\n", etudiants[i].nom);
        for (int j = 0; j < MN; j++) {
            fprintf(file, "%.2f ", etudiants[i].notes[j]);
        }
        fprintf(file, "\n%.2f\n", etudiants[i].moyenne);
        fprintf(file, "%s\n", etudiants[i].mention);
    }

    fclose(file);
    printf("Données sauvegardées avec succès dans etudiants.txt.\n");
}

void load(int *l, Etudiant etudiants[]) {
    FILE *file = fopen("etudiants.txt", "r");
    if (file == NULL) {
        printf("Aucune donnée sauvegardée trouvée. Démarrage avec une liste vide.\n");
        *l = 0;
        return 1;
    }

    fscanf(file, "%d\n", l); 

    for (int i = 0; i < *l; i++) {
        fgets(etudiants[i].nom, ME, file);
        etudiants[i].nom[strcspn(etudiants[i].nom, "\n")] = '\0';

        for (int j = 0; j < MN; j++) {
            fscanf(file, "%f", &etudiants[i].notes[j]);
        }
        fscanf(file, "\n%f\n", &etudiants[i].moyenne);

        fgets(etudiants[i].mention, sizeof(etudiants[i].mention), file);
        etudiants[i].mention[strcspn(etudiants[i].mention, "\n")] = '\0';
    }

    fclose(file);
    printf("Données chargées avec succès depuis etudiants.txt.\n");
}

void search_etudiant(Etudiant etudiants[], int l) {
    getchar();
    if (l == 0) {
        printf("La liste est vide. Aucun étudiant à rechercher.\n");
        return;
    }

    char nom[30];
    printf("Entrez le nom de l'étudiant à rechercher: ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    for (int i = 0; i < l; i++) {
        if (strcmp(etudiants[i].nom,nom) == 0) {
            printf("\nÉtudiant trouvé:\n");
            afficher_etudiant(etudiants[i]);
            break;
        }
    }
    printf("Étudiant non trouvé.\n");
}

void afficher_etudiant(Etudiant etudiant) {
    printf("Nom: %s\n", etudiant.nom);
    
    for (int j = 0; j < MN; j++) {
       
        printf("note %d %.2f ",j+1, etudiant.notes[j]);
    }
    printf("\nMoyenne: %.2f\n", etudiant.moyenne);
    printf("Mention: %s\n", etudiant.mention);
}

void modifier_etudiant(Etudiant etudiants[], int l) {
    getchar();
    if (l == 0) {
        printf("La liste est vide. Aucun étudiant à modifier.\n");
        return;
    }

    char nom[30];
    printf("Entrez le nom de l'étudiant à modifier: ");
    fgets(nom, sizeof(nom), stdin);
    nom[strcspn(nom, "\n")] = '\0';

    int index = -1;
    for (int i = 0; i < l; i++) {
        if (strcmp(etudiants[i].nom, nom) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Étudiant non trouvé.\n");
        return;
    }

    printf("\nModification de l'étudiant: %s\n", etudiants[index].nom);
    printf("================================\n");

    
    char nouveauNom[30];
    printf("Nouveau nom (laissez vide pour ne pas changer): ");
    fgets(nouveauNom, sizeof(nouveauNom), stdin);
    nouveauNom[strcspn(nouveauNom, "\n")] = '\0';
    
    if (strlen(nouveauNom) > 0) {
        strcpy(etudiants[index].nom, nouveauNom);
    }

    printf("\nModification des notes (laissez vide pour ne pas changer):\n");
    float sum = 0;
    for (int i = 0; i < MN; i++) {
        char input[10];
        printf("Note %d (actuelle: %.2f): ", i+1, etudiants[index].notes[i]);
        fgets(input, sizeof(input), stdin);
        
        if (strlen(input) > 1) { 
            float nouvelleNote;
            if (sscanf(input, "%f", &nouvelleNote) == 1 && 
                nouvelleNote >= 0 && nouvelleNote <= 20) {
                etudiants[index].notes[i] = nouvelleNote;
            } else {
                printf("Note invalide. La note actuelle est conservée.\n");
            }
        }
        sum += etudiants[index].notes[i];
    }

    etudiants[index].moyenne = sum / MN;
    calculer_mention(&etudiants[index]);

    printf("\nModification réussie! Voici les nouvelles informations:\n");
    afficher_etudiant(etudiants[index]);
}

void afficher_menu() {
    printf("\n========= MENU =========\n");
    printf("1. Ajouter un étudiant\n");
    printf("2. Afficher la liste des étudiants\n");
    printf("3. Afficher le meilleur étudiant\n");
    printf("4. Rechercher un étudiant par nom\n");
    printf("5. Modifier un étudiant\n");
    printf("6. Trier les étudiants par moyenne\n");
    printf("7. Supprimer un étudiant\n");
    printf("8. Afficher les statistiques\n");
    printf("9. Filtrer les étudiants\n");
    printf("0. Quitter\n");
}

void gerer_choix(int choix, Etudiant etudiants[], int *l) {
    int NumEtudiant, p, k, o;
    char nom[Me];
    switch (choix) {
        case 1:
            printf("Entrez le nombre d'étudiants: ");
            if (scanf("%d", &NumEtudiant) != 1) {
                printf("Entrée invalide. Veuillez entrer un nombre.\n");
                while (getchar() != '\n');
                break;
            }
            getchar();
            if (NumEtudiant > 30) {
                printf("Le nombre d'étudiants ne doit pas dépasser 30.\n");
                break;
            }
            if (NumEtudiant + *l > 30) {
                printf("Il n'existe pas assez de place pour ajouter ces élèves.\n");
                p = *l + NumEtudiant;
                k = p - 30;
                o = NumEtudiant - k;
                printf("Il reste %d places pour ajouter des étudiants.\n", o);
                break;
            }
            for (int i = 0; i < NumEtudiant; i++) {
                printf("Entrez le nom de l'étudiant %d: ", i + 1);
                setbuf(stdin, NULL);
                fgets(nom, Me, stdin);
                nom[strcspn(nom, "\n")] = '\0';
                if (strlen(nom) == 0 || strlen(nom) > 30 || nom[0] == ' ' ||
                    strcspn(nom, "0123456789") != strlen(nom) ||
                    strcspn(nom, ".,;:!?'") != strlen(nom)) {
                    printf("Nom invalide. Veuillez réessayer.\n");
                    i--;
                    continue;
                }
                int duplicate = 0;
                for (int j = 0; j < *l; j++) {
                    if (strcmp(etudiants[j].nom, nom) == 0) {
                        printf("Cet étudiant existe déjà.\n");
                        duplicate = 1;
                        break;
                    }
                }
                if (duplicate) {
                    i--;
                    continue;
                }
                strcpy(etudiants[*l].nom, nom);
                scan_moy(*l, etudiants);
                calculer_mention(&etudiants[*l]);
                printf("Étudiant %s ajouté avec succès.\n", etudiants[*l].nom);
                (*l)++;
            }
            break;
        case 2:
            afficher_etudiants(etudiants, *l);
            break;
        case 3:
            if (*l == 0) {
                printf("La liste des étudiants est vide.\n");
                break;
            }
            int bestIndex = 0;
            for(int i = 1; i < *l; i++) {
                if (etudiants[i].moyenne > etudiants[bestIndex].moyenne) {
                    bestIndex = i;
                }
            }
            printf("Le meilleur étudiant est %s avec une moyenne de %.2f.\n",etudiants[bestIndex].nom, etudiants[bestIndex].moyenne);
            break;
        case 4:
            search_etudiant(etudiants, *l);
            break;
        case 5:
            modifier_etudiant(etudiants, *l); 
            break;
        case 6:
            if (*l == 0) {
                printf("La liste des étudiants est vide.\n");
                break;
            }
            for (int i = 0; i < *l - 1; i++) {
                for (int j = i + 1; j < *l; j++) {
                    if (etudiants[i].moyenne < etudiants[j].moyenne) {
                        Etudiant temp = etudiants[i];
                        etudiants[i] = etudiants[j];
                        etudiants[j] = temp;
                    }
                }
            }
            afficher_etudiants(etudiants, *l);
            break;
        case 7:
            if (*l == 0) {
                printf("La liste des étudiants est vide.\n");
                break;
            }
            getchar();
            printf("Entrez le nom de l'étudiant à supprimer: ");
            fgets(nom, Me, stdin);
            nom[strcspn(nom, "\n")] = '\0';
            int found = -1;
            for (int i = 0; i < *l; i++) {
                if (strcmp(etudiants[i].nom, nom) == 0) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("Étudiant non trouvé.\n");
                break;
            }
            for (int i = found; i < *l - 1; i++) {
                etudiants[i] = etudiants[i + 1];
            }
            (*l)--;
            printf("Étudiant supprimé avec succès.\n");
            break;
        case 8:
            if (*l == 0) {
                printf("La liste des étudiants est vide.\n");
                break;
            }
            float moygen = 0;
            for (int i = 0; i < *l; i++) {
                moygen += etudiants[i].moyenne;
            }
            moygen /= *l;
            printf("Moyenne générale des étudiants: %.2f\n", moygen);
            int countPass = 0, countFail = 0;
            for (int i = 0; i < *l; i++) {
                if (etudiants[i].moyenne >= 10) {
                    countPass++;
                } else {
                    countFail++;
                }
            }
            printf("Nombre d'étudiants avec une moyenne >= 10: %d\n", countPass);
            printf("Nombre d'étudiants avec une moyenne < 10: %d\n", countFail);
            break;
        case 9:
            if (*l == 0) {
                printf("La liste des étudiants est vide.\n");
                break;
            }
            printf("======= MENU FILTRAGE =======\n");
            printf("1. Afficher les étudiants avec une moyenne >= 10\n");
            printf("2. Afficher les étudiants avec une moyenne < 10\n");
            int n;
            printf("Votre choix: ");
            scanf("%d", &n);
            if (n == 1) {
                int aucun = 0;
                for (int i = 0; i < *l; i++) {
                    if (etudiants[i].moyenne >= 10) {
                        printf("L'étudiant %d est %s\n", i + 1, etudiants[i].nom);
                        aucun++;
                    }
                }
                if (aucun == 0) {
                    printf("Aucun étudiant trouvé.\n");
                }
            } else if (n == 2) {
                int aucun = 0;
                for (int i = 0; i < *l; i++) {
                    if (etudiants[i].moyenne < 10) {
                        printf("L'étudiant %d est %s\n", i + 1, etudiants[i].nom);
                        aucun++;
                    }
                }
                if (aucun == 0) {
                    printf("Aucun étudiant trouvé.\n");
                }
            } else {
                printf("Choix invalide.\n");
            }
            break;
        default:
            printf("Choix invalide. Veuillez réessayer.\n");
            break;
    } 
}