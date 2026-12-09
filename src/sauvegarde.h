#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "structures.h"

int sauvegarder_partie(const Partie *p, const char *fichier);

int charger_partie(Partie *p, const char *fichier);

#endif
