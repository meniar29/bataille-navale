#ifndef INTERFACE_H
#define INTERFACE_H
#include "structures.h"
#define SAISIE_OK        1  
#define SAISIE_ANNULER   2   
#define SAISIE_SAUVER    3  
#define SAISIE_QUITTER   4  
#define SAISIE_ERREUR   -1 

void effacer_ecran(void);
void afficher_grilles(const Partie *p, int joueur);
int  saisir_coordonnees(int *l, int *c);
int  saisir_choix(int min, int max);  
void attendre_entree(void);
void saisir_placement( Joueur *j);
void ecran_passage_joueur(void);

#endif
