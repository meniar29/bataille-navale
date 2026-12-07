#ifndef GRILLE_H
#define GRILLE_H

#include "structures.h"

/* Initialiser la grille d'un joueur */
void initialiser_grille(Joueur *j);

/* Afficher la grille des bateaux */
void afficher_grille_bateaux(const Joueur *j);

/* Afficher la grille des tirs */
void afficher_grille_tirs(const Joueur *j);

/* Vérifier si un bateau peut être placé */
int position_valide(const Joueur *j, int ligne, int colonne,
                    int taille, int horizontal);

/* Placer un bateau */
int placer_bateau(Joueur *j, int indice, int ligne,
                  int colonne, int horizontal);

/* Placer aléatoirement les bateaux */
void placement_aleatoire(Joueur *j);

#endif
