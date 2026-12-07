#include <stdio.h>
#include <stdlib.h>
#include "grille.h"

/* Initialiser les deux grilles d'un joueur */
void initialiser_grille(Joueur *j)
{
    int i, k;

    for (i = 0; i < TAILLE; i++)
    {
        for (k = 0; k < TAILLE; k++)
        {
            j->grille[i][k] = '~';
            j->tirs[i][k] = '~';
        }
    }
}

/* Afficher la grille contenant les bateaux */
void afficher_grille_bateaux(const Joueur *j)
{
    int i, k;

    printf("\n    ");
    for (k = 0; k < TAILLE; k++)
        printf("%d ", k);

    printf("\n");

    for (i = 0; i < TAILLE; i++)
    {
        printf("%2d  ", i);

        for (k = 0; k < TAILLE; k++)
            printf("%c ", j->grille[i][k]);

        printf("\n");
    }
}

/* Afficher la grille des tirs */
void afficher_grille_tirs(const Joueur *j)
{
    int i, k;

    printf("\n    ");
    for (k = 0; k < TAILLE; k++)
        printf("%d ", k);

    printf("\n");

    for (i = 0; i < TAILLE; i++)
    {
        printf("%2d  ", i);

        for (k = 0; k < TAILLE; k++)
            printf("%c ", j->tirs[i][k]);

        printf("\n");
    }
}

/* Vérifier si une position est valide */
int position_valide(const Joueur *j, int ligne, int colonne,
                    int taille, int horizontal)
{
    int i;

    if (taille <= 0 || ligne < 0 || ligne >= TAILLE ||
        colonne < 0 || colonne >= TAILLE)
        return 0;

    if (horizontal == 1)
    {
        if (colonne + taille > TAILLE)
            return 0;

        for (i = 0; i < taille; i++)
        {
            if (j->grille[ligne][colonne + i] != '~')
                return 0;
        }
    }
    else
    {
        if (ligne + taille > TAILLE)
            return 0;

        for (i = 0; i < taille; i++)
        {
            if (j->grille[ligne + i][colonne] != '~')
                return 0;
        }
    }

    return 1;
}

/* Placer un bateau sur la grille */
int placer_bateau(Joueur *j, int indice, int ligne,
                  int colonne, int horizontal)
{
    int i;
    Bateau *b;

    if (indice < 0 || indice >= NB_BATEAUX)
        return 0;

    b = &j->flotte[indice];

    if (!position_valide(j, ligne, colonne,
                         b->taille, horizontal))
        return 0;

    b->ligne = ligne;
    b->colonne = colonne;
    b->horizontal = horizontal;
    b->touches = 0;
    b->coule = 0;

    for (i = 0; i < b->taille; i++)
    {
        if (horizontal == 1)
            j->grille[ligne][colonne + i] = 'B';
        else
            j->grille[ligne + i][colonne] = 'B';
    }

    return 1;
}

/* Placement aleatoire des cinq bateaux */
void placement_aleatoire(Joueur *j)
{
    int tailles[NB_BATEAUX] = {5, 4, 3, 3, 2};

    char *noms[NB_BATEAUX] = {
        "Porte-avions",
        "Croiseur",
        "Contre-torpilleur",
        "Sous-marin",
        "Torpilleur"
    };

    int i, ligne, colonne, horizontal;

    initialiser_grille(j);

    for (i = 0; i < NB_BATEAUX; i++)
    {
        snprintf(j->flotte[i].nom,
                 sizeof(j->flotte[i].nom), "%s", noms[i]);

        j->flotte[i].taille = tailles[i];

        do
        {
            ligne = rand() % TAILLE;
            colonne = rand() % TAILLE;
            horizontal = rand() % 2;

        } while (!placer_bateau(j, i, ligne,
                                colonne, horizontal));
    }
}
