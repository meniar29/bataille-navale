#include <stdio.h>
#include <stdlib.h>
#include "ordinateur.h"
#include "file.h"
#include "tirs.h"


static int deja_visee(const Joueur *def, int l, int c) {
    return def->tirs[l][c] != '~';
}


static void ajouter_voisins(Partie *p, int def, int l, int c) {
    int dl[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        int nl = l + dl[i];
        int nc = c + dc[i];
        if (nl >= 0 && nl < TAILLE && nc >= 0 && nc < TAILLE
            && !deja_visee(&p->joueurs[def], nl, nc)
            && !file_contient(&p->cibles_ia, nl, nc)) {
            enfiler(&p->cibles_ia, nl, nc);
        }
    }
}


static int prochaine_cible(Partie *p, int def, int *l, int *c) {
    while (defiler(&p->cibles_ia, l, c)) {
        if (!deja_visee(&p->joueurs[def], *l, *c)) return 1;
    }
    return 0;
}

void tour_ordinateur(Partie *p) {
    int att = p->tour;
    int def = 1 - att;
    int l, c;

    
    if (!prochaine_cible(p, def, &l, &c)) {
        do {
            l = rand() % TAILLE;
            c = rand() % TAILLE;
        } while (deja_visee(&p->joueurs[def], l, c));
    }

    int r = tirer(p, att, l, c);  

    printf("L'ordinateur tire en %c%d : ", 'A' + c, l + 1);
    if (r == 0) printf("Manque\n");
    else if (r == 1) printf("Touche !\n");
    else if (r == 2) printf("Coule !\n");

    if (r == 1) ajouter_voisins(p, def, l, c);
    else if (r == 2) vider_file(&p->cibles_ia);
}
