#ifndef TIRS_H
#define TIRS_H
#include "structures.h"

int tirer(Partie **p, int attaquant, int l, int c);
int trouver_bateau(Joueur *j, int l, int c);
int bateaux_restants(const Joueur *j);
int partie_gagnee(const Joueur *j);
int annuler_dernier_coup(Partie *p);

#endif
