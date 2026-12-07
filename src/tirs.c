
#include <stdio.h>
#include "tirs.h"
#include "pile.h"
#include "historique.h"
#include "file.h"
int trouver_bateau(Joueur *j, int l, int c)
{
    int i;

    if (j == NULL || l < 0 || l >= TAILLE ||
        c < 0 || c >= TAILLE)
        return -1;

    for (i = 0; i < NB_BATEAUX; i++)
    {
        Bateau *b = &j->flotte[i];

        if (b->horizontal == 1)
        {
            if (l == b->ligne &&
                c >= b->colonne &&
                c < b->colonne + b->taille)
                return i;
        }
        else
        {
            if (c == b->colonne &&
                l >= b->ligne &&
                l < b->ligne + b->taille)
                return i;
        }
    }

    return -1;
}
int tirer(Partie **p, int attaquant, int l, int c)
{
    int adversaire;
    int idx;
    int resultat;

    Coup coup;

    if (p == NULL || *p == NULL ||
        attaquant < 0 || attaquant > 1)
        return -1;

    adversaire = 1 - attaquant;

    Joueur *j = &(*p)->joueurs[adversaire];
    if (l < 0 || l >= TAILLE ||
        c < 0 || c >= TAILLE)
        return -1;
    if (j->tirs[l][c] != '~')
        return -1;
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
        if (j->flotte[idx].touches >=
            j->flotte[idx].taille)
        {
            j->flotte[idx].coule = 1;
            resultat = 2;
        }
        else
        {
            resultat = 1;
        }
    }
    coup.joueur = attaquant;
    coup.ligne = l;
    coup.colonne = c;
    coup.resultat = resultat;
    coup.bateau_idx = idx;
    if (!histo_ajouter(&(*p)->histo, coup))
    {
        j->tirs[l][c] = '~';

        if (idx != -1)
        {
            j->flotte[idx].touches--;
            j->flotte[idx].coule = 0;
        }

        return -1;
    }
    if (!empiler(&(*p)->annulations, coup))
    {
        Coup temp;
        histo_retirer_dernier(&(*p)->histo, &temp);

        j->tirs[l][c] = '~';

        if (idx != -1)
        {
            j->flotte[idx].touches--;
            j->flotte[idx].coule = 0;
        }

        return -1;
    }
    (*p)->tour = adversaire;

    return resultat;
}
int bateaux_restants(const Joueur *j)
{
    int i;
    int compteur = 0;

    if (j == NULL)
        return 0;

    for (i = 0; i < NB_BATEAUX; i++)
    {
        if (j->flotte[i].coule == 0)
            compteur++;
    }

    return compteur;
}
int partie_gagnee(const Joueur *j)
{
    if (j == NULL)
        return 0;

    return (bateaux_restants(j) == 0);
}
int annuler_dernier_coup(Partie *p)
{
    Coup coup;
    Coup temp;
    int adversaire;

    if (p == NULL)
        return 0;
    if (pile_vide(&p->annulations))
        return 0;
    if (!depiler(&p->annulations, &coup))
        return 0;

    adversaire = 1 - coup.joueur;

    Joueur *j = &p->joueurs[adversaire];
    j->tirs[coup.ligne][coup.colonne] = '~';
    if (coup.bateau_idx >= 0 &&
        coup.bateau_idx < NB_BATEAUX)
    {
        j->flotte[coup.bateau_idx].touches--;

        j->flotte[coup.bateau_idx].coule = 0;
    }
    if (!histo_retirer_dernier(&p->histo, &temp))

    p->tour = coup.joueur;
    vider_file(&p->cibles_ia);

    return 1;
}
