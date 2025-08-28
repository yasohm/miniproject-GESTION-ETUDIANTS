#ifndef STRUCTS_H
#define STRUCTS_H

#define ME 30
#define MN 5


typedef struct {
    char nom[30];
    float notes[MN];
    float moyenne;
    char mention[12];
}Etudiant;

extern Etudiant etudiants[100];

#endif