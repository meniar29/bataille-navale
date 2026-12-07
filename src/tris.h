
#ifndef TIRS_H
#define TIRS_H

#include "structures.h"

/* Module 3 : Gestion des tirs */
int tirer(Partie *p, int attaquant, int l, int c);
int trouver_bateau(Joueur *j, int l, int c);

/* Module 5 : Suivi de l'etat */
int bateaux_restants(const Joueur *j);
int partie_gagnee(const Joueur *j);
int case_deja_visee(const Joueur *j, int l, int c);

/* Statistiques */
int nombre_tirs(const Joueur *j);
int nombre_touches(const Joueur *j);
float precision(const Joueur *j);

#endif
