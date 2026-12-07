
#ifndef PILE_H
#define PILE_H

#include "structures.h"

/* Initialiser une pile */
void pile_init(Pile *p);

/* Ajouter un coup au sommet de la pile */
int empiler(Pile *p, Coup coup);

/* Retirer le dernier coup */
int depiler(Pile *p, Coup *coup);

/* Vérifier si la pile est vide */
int pile_vide(const Pile *p);

/* Libérer toute la mémoire de la pile */
void pile_liberer(Pile *p);

#endif
