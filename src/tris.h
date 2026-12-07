#ifndef TIRS_H
#define TIRS_H

#include "structures.h"

/* Rechercher un bateau sur une case */
int trouver_bateau(Joueur *j, int l, int c);

/* Vérifier si une case a déjà été visée */
int case_deja_visee(const Joueur *defenseur, int l, int c);

/* Effectuer une attaque */
int tirer(Partie *p, int attaquant, int l, int c);

/* Compter les bateaux qui ne sont pas encore coulés */
int bateaux_restants(const Joueur *j);

/* Vérifier si tous les bateaux sont coulés */
int partie_gagnee(const Joueur *j);

#endif
