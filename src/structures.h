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
    char grille[TAILLE][TAILLE];   /* ses bateaux : '~' ou 'B' */
    char tirs[TAILLE][TAILLE];     /* tirs recus : '~', 'X', 'O' */
    Bateau flotte[NB_BATEAUX];
    int est_ordinateur;
} Joueur;

/* Un coup joue : contient de quoi l'annuler */
typedef struct {
    int joueur;        /* 0 ou 1 */
    int ligne, colonne;
    int resultat;      /* 0 manque, 1 touche, 2 coule */
    int bateau_idx;    /* -1 si manque */
} Coup;

typedef struct NoeudHisto { Coup coup; struct NoeudHisto *suivant; } NoeudHisto;
typedef struct { NoeudHisto *tete; int taille; } Historique;

typedef struct NoeudPile { Coup coup; struct NoeudPile *suivant; } NoeudPile;
typedef struct { NoeudPile *sommet; int taille; } Pile;

typedef struct Cible { int ligne, colonne; struct Cible *suivant; } Cible;
typedef struct { Cible *debut, *fin; } File;

typedef struct {
    Joueur joueurs[2];
    int tour;              /* 0 ou 1 */
    int mode;              /* 1 = contre ordinateur, 2 = deux joueurs */
    Historique histo;
    Pile annulations;
    File cibles_ia;
} Partie;

#endif
