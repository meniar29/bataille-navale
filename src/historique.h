#include "structures.h"
void histo_init(historique*h);
int histo_ajouter(historique *h,Coup c);
int histo_retirer_dernier(historique *h,Coup *c);
void histo_afficher(const historique *h,int n);
void histo_liberer(historique *h);
