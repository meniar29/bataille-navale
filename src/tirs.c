
#include <stdio.h>
#include "tirs.h"
#include "pile.h"

/* Verifier si une case a deja ete visee */
int case_deja_visee(const Joueur *j, int l, int c)
{
    if (l < 0 || l >= TAILLE || c < 0 || c >= TAILLE)
        return 1;

    return (j->tirs[l][c] != '~');
}

/* Chercher un bateau sur une case */
int trouver_bateau(Joueur *j, int l, int c)
{
    int i;

    if (l < 0 || l >= TAILLE || c < 0 || c >= TAILLE)
        return -1;

    for (i = 0; i < NB_BATEAUX; i++)
    {
        Bateau *b = &j->flotte[i];

        if (b->horizontal == 1)
        {
            if (l == b->ligne &&
                c >= b->colonne &&
                c < b->colonne + b->taille)
            {
                return i;
            }
        }
        else
        {
            if (c == b->colonne &&
                l >= b->ligne &&
                l < b->ligne + b->taille)
            {
                return i;
            }
        }
    }

    return -1;
}

/* Effectuer un tir */
int tirer(Partie *p, int attaquant, int l, int c)
{
    int adversaire;
    int idx;
    int resultat;

    Coup coup;

    if (p == NULL || attaquant < 0 || attaquant > 1)
        return -1;

    adversaire = 1 - attaquant;

    Joueur *j = &p->joueurs[adversaire];

    /* Verifier les coordonnees */
    if (l < 0 || l >= TAILLE || c < 0 || c >= TAILLE)
        return -1;

    /* Verifier si la case a deja ete visee */
    if (case_deja_visee(j, l, c))
        return -1;

    /* Chercher un bateau */
    idx = trouver_bateau(j, l, c);

    if (idx == -1)
    {
        j->tirs[l][c] = 'O';
        resultat = 0;
    }
    else
    {
        j->tirs[l][c] = 'X';

        j->flotte[idx].touches++;

        if (j->flotte[idx].touches >= j->flotte[idx].taille)
        {
            j->flotte[idx].coule = 1;
            resultat = 2;
        }
        else
        {
            resultat = 1;
        }
    }

    /* Creer le coup */
    coup.joueur = attaquant;
    coup.ligne = l;
    coup.colonne = c;
    coup.resultat = resultat;
    coup.bateau_idx = idx;

    /* Ajouter a l'historique */
    if (!histo_ajouter(&p->histo, coup))
    {
        j->tirs[l][c] = '~';

        if (idx != -1)
            j->flotte[idx].touches--;

        return -1;
    }

    /* Ajouter a la pile */
    if (!empiler(&p->annulations, coup))
    {
        Coup temp;
        histo_retirer_dernier(&p->histo, &temp);

        j->tirs[l][c] = '~';

        if (idx != -1)
        {
            j->flotte[idx].touches--;
            j->flotte[idx].coule = 0;
        }

        return -1;
    }

    /* Changer le tour */
    p->tour = adversaire;

    return resultat;
}

/* Compter les bateaux non coules */
int bateaux_restants(const Joueur *j)
{
    int i;
    int compteur = 0;

    for (i = 0; i < NB_BATEAUX; i++)
    {
        if (j->flotte[i].coule == 0)
            compteur++;
    }

    return compteur;
}

/* Verifier si tous les bateaux sont coules */
int partie_gagnee(const Joueur *j)
{
    return (bateaux_restants(j) == 0);
}

/* Compter les tirs recus */
int nombre_tirs(const Joueur *j)
{
    int l, c;
    int compteur = 0;

    for (l = 0; l < TAILLE; l++)
    {
        for (c = 0; c < TAILLE; c++)
        {
            if (j->tirs[l][c] == 'X' ||
                j->tirs[l][c] == 'O')
            {
                compteur++;
            }
        }
    }

    return compteur;
}

/* Compter les touches */
int nombre_touches(const Joueur *j)
{
    int l, c;
    int compteur = 0;

    for (l = 0; l < TAILLE; l++)
    {
        for (c = 0; c < TAILLE; c++)
        {
            if (j->tirs[l][c] == 'X')
                compteur++;
        }
    }

    return compteur;
}

/* Calculer la precision en pourcentage */
float precision(const Joueur *j)
{
    int tirs = nombre_tirs(j);

    if (tirs == 0)
        return 0.0f;

    return (float)nombre_touches(j) * 100 / tirs;
}

