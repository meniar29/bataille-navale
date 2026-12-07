#include <stdlib.h>
#include "file.h"

void file_init(File *f) {
    f->debut = NULL;
    f->fin = NULL;
}

int file_vide(const File *f) {
    return f->debut == NULL;
}


int enfiler(File *f, int l, int c) {
    Cible *n = malloc(sizeof(Cible));
    if (n == NULL) return 0;
    n->ligne = l;
    n->colonne = c;
    n->suivant = NULL;
    if (file_vide(f)) f->debut = n;
    else f->fin->suivant = n;
    f->fin = n;
    return 1;
}


int defiler(File *f, int *l, int *c) {
    if (file_vide(f)) return 0;
    Cible *n = f->debut;
    *l = n->ligne;
    *c = n->colonne;
    f->debut = n->suivant;
    if (f->debut == NULL) f->fin = NULL;
    free(n);
    return 1;
}

void vider_file(File *f) {
    int l, c;
    while (defiler(f, &l, &c)) { }
}


int file_contient(const File *f, int l, int c) {
    for (const Cible *n = f->debut; n != NULL; n = n->suivant)
        if (n->ligne == l && n->colonne == c) return 1;
    return 0;
}
