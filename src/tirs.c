
#include <stdio.h>
#include "tirs.h"
#include "pile.h"
#include "historique.h"
#include "file.h"

/* Chercher un bateau sur une case */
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

/* Effectuer un tir */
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

    /* Verifier les coordonnees */
    if (l < 0 || l >= TAILLE ||
        c < 0 || c >= TAILLE)
        return -1;

    /* Verifier si la case a deja ete visee */
    if (j->tirs[l][c] != '~')
        return -1;

    /* Chercher un bateau */
    idx = trouver_bateau(j, l, c);

    /* Tir manque */
    if (idx == -1)
    {
        j->tirs[l][c] = 'O';
        resultat = 0;
    }
    else
    {
        /* Bateau touche */
        j->tirs[l][c] = 'X';
        j->flotte[idx].touches++;

        /* Verifier si le bateau est coule */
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

    /* Enregistrer les informations du coup */
    coup.joueur = attaquant;
    coup.ligne = l;
    coup.colonne = c;
    coup.resultat = resultat;
    coup.bateau_idx = idx;

    /* Ajouter le coup a l'historique */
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

    /* Empiler le coup pour permettre son annulation */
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

    /* Passer le tour a l'autre joueur */
    (*p)->tour = adversaire;

    return resultat;
}

/* Compter les bateaux qui ne sont pas encore coules */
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

/* Verifier si tous les bateaux sont coules */
int partie_gagnee(const Joueur *j)
{
    if (j == NULL)
        return 0;

    return (bateaux_restants(j) == 0);
}

/* Annuler le dernier coup */
int annuler_dernier_coup(Partie *p)
{
    Coup coup;
    Coup temp;
    int adversaire;

    if (p == NULL)
        return 0;

    /* Verifier si la pile est vide */
    if (pile_vide(&p->annulations))
        return 0;

    /* Retirer le dernier coup de la pile */
    if (!depiler(&p->annulations, &coup))
        return 0;

    adversaire = 1 - coup.joueur;

    Joueur *j = &p->joueurs[adversaire];

    /* Remettre la case a son etat initial */
    j->tirs[coup.ligne][coup.colonne] = '~';

    /* Annuler les touches du bateau */
    if (coup.bateau_idx >= 0 &&
        coup.bateau_idx < NB_BATEAUX)
    {
        j->flotte[coup.bateau_idx].touches--;

        j->flotte[coup.bateau_idx].coule = 0;
    }

    /* Retirer le coup de l'historique */
    if (!histo_retirer_dernier(&p->histo, &temp))
        return 0;

    /* Redonner le tour au joueur qui avait tire */
    p->tour = coup.joueur;

    /* Vider les anciennes cibles de l'IA */
    vider_file(&p->cibles_ia);

    return 1;
}
