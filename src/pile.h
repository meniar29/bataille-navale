
#ifndef PILE_H
#define PILE_H

#include "structures.h"

void pile_init(Pile *p);
int empiler(Pile *p, Coup c);
int depiler(Pile *p, Coup *c);
int pile_vide(const Pile *p);
void pile_liberer(Pile *p);

#endif
