#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include <stdio.h>
#include <stdlib.h>
#include "historique.h"

void histo_init(Historique *h) {
    h->tete = NULL;
    h->taille = 0;
}


int histo_ajouter(Historique *h, Coup c) {
    NoeudHisto *p = malloc(sizeof(NoeudHisto));
    if (p == NULL) return 0;
    p->coup = c;
    p->suivant = h->tete;
    h->tete = p;
    h->taille++;
    return 1;
}


int histo_retirer_dernier(Historique *h, Coup *c) {
    if (h->tete == NULL) return 0;
    NoeudHisto *p = h->tete;
    if (c != NULL) *c = p->coup;
    h->tete = p->suivant;
    free(p);
    h->taille--;
    return 1;
}

void histo_afficher(const Historique *h, int n) {
    const NoeudHisto *p = h->tete;
    int v = 0;
    while (p != NULL && v < n) {
       const char *res;

       if (p->coup.resultat == 0)
       res = "Manque";
       else if (p->coup.resultat == 1)
       res = "Touche";
       else
       res = "Coule";
        printf("Joueur %d : %c%d -> %s\n", p->coup.joueur + 1,
               'A' + p->coup.ligne, p->coup.colonne + 1, res);
        p = p->suivant;
        v++;
    }
}

void histo_liberer(Historique *h) {
    NoeudHisto *p = h->tete, *suiv;
    while (p != NULL) {
        suiv = p->suivant;
        free(p);
        p = suiv;
    }
    h->tete = NULL;
    h->taille = 0;
}
