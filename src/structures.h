#ifndef STRUCTURES_H
#define STRUCTURES_H

#define TAILLE 10
#define NB_BATEAUX 5

typedef struct {
    char nom[20];
    int taille, ligne, colonne, horizontal;
    int touches, coule;
} Bateau;

typedef struct {
    char grille[TAILLE][TAILLE];   
    char tirs[TAILLE][TAILLE];     
    Bateau flotte[NB_BATEAUX];
    int est_ordinateur;
} Joueur;
typedef struct {
    int joueur;       
    int ligne, colonne;
    int resultat;      
    int bateau_idx;    
} Coup;

typedef struct NoeudHisto { Coup coup; struct NoeudHisto *suivant; } NoeudHisto;
typedef struct { NoeudHisto *tete; int taille; } Historique;

typedef struct NoeudPile { Coup coup; struct NoeudPile *suivant; } NoeudPile;
typedef struct { NoeudPile *sommet; int taille; } Pile;

typedef struct Cible { int ligne, colonne; struct Cible *suivant; } Cible;
typedef struct { Cible *debut, *fin; } File;

typedef struct {
    Joueur joueurs[2];
    int tour;              
    int mode;             
    Historique histo;
    Pile annulations;
    File cibles_ia;
} Partie;

#endif
