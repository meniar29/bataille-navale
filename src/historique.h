#include "structures.h"
void histo_init(Historique*h);
int histo_ajouter(Historique *h,Coup c);
int histo_retirer_dernier(Historique *h,Coup *c);
void histo_afficher(const Historique *h,int n);
void histo_liberer(Historique *h);
