#ifndef JEU_H
#define JEU_H

#include "structures.h"

void partie_init(Partie *p, int mode);
void preparer_partie(Partie *p);  
void partie_liberer(Partie *p);
void jouer_partie(Partie *p);

#endif
