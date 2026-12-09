#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "grille.h"

void initialiser_joueur(Joueur *j) {
    for (int i = 0; i < TAILLE; i++) {
        for (int k = 0; k < TAILLE; k++) {
            j->grille[i][k] = '~';
            j->tirs[i][k] = '~';
        }
    }
    j->est_ordinateur = 0;

    strcpy(j->flotte[0].nom, "Porte-avions");
    j->flotte[0].taille = 5;
    strcpy(j->flotte[1].nom, "Croiseur");
    j->flotte[1].taille = 4;
    strcpy(j->flotte[2].nom, "Contre-torpilleur");
    j->flotte[2].taille = 3;
    strcpy(j->flotte[3].nom, "Sous-marin");
    j->flotte[3].taille = 3;
    strcpy(j->flotte[4].nom, "Torpilleur");
    j->flotte[4].taille = 2;

    for (int i = 0; i < NB_BATEAUX; i++) {
        j->flotte[i].ligne = -1;        /* -1 = pas encore place */
        j->flotte[i].colonne = -1;
        j->flotte[i].horizontal = 1;
        j->flotte[i].touches = 0;
        j->flotte[i].coule = 0;
    }
}
int placement_valide(Joueur *j, Bateau *b, int l, int c, int horiz) {
    if (b->taille <= 0 || l < 0 || l >= TAILLE || c < 0 || c >= TAILLE)
        return 0;

    if (horiz) {
        if (c + b->taille > TAILLE) return 0;
        for (int i = 0; i < b->taille; i++)
            if (j->grille[l][c + i] != '~') return 0;
    } else {
        if (l + b->taille > TAILLE) return 0;
        for (int i = 0; i < b->taille; i++)
            if (j->grille[l + i][c] != '~') return 0;
    }
    return 1;
}

int placer_bateau(Joueur *j, int idx, int l, int c, int horiz) {
    if (idx < 0 || idx >= NB_BATEAUX) return 0;
    Bateau *b = &j->flotte[idx];

    if (!placement_valide(j, b, l, c, horiz)) return 0;

    b->ligne = l;
    b->colonne = c;
    b->horizontal = horiz ? 1 : 0;
    b->touches = 0;
    b->coule = 0;
    for (int i = 0; i < b->taille; i++) {
        if (horiz) j->grille[l][c + i] = 'B';
        else       j->grille[l + i][c] = 'B';
    }
    return 1;
}

void placer_flotte_aleatoire(Joueur *j) {
    /* repartir d'une grille vide, les bateaux deja poses sont retires */
    for (int i = 0; i < TAILLE; i++)
        for (int k = 0; k < TAILLE; k++)
            j->grille[i][k] = '~';
    for (int i = 0; i < NB_BATEAUX; i++) {
        j->flotte[i].ligne = -1;
        j->flotte[i].colonne = -1;
        j->flotte[i].touches = 0;
        j->flotte[i].coule = 0;
    }

    for (int i = 0; i < NB_BATEAUX; i++) {
        int l, c, h;
        do {
            l = rand() % TAILLE;
            c = rand() % TAILLE;
            h = rand() % 2;
        } while (!placement_valide(j, &j->flotte[i], l, c, h));
        placer_bateau(j, i, l, c, h);
    }
}


