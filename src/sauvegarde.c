#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sauvegarde.h"

#define ENTETE "BATAILLE_NAVALE_V1"
#define MAX_COUPS (2 * TAILLE * TAILLE)

static void ecrire_coup(FILE *f, const Coup *c) {
    fprintf(f, "%d %d %d %d %d\n", c->joueur, c->ligne, c->colonne, c->resultat, c->bateau_idx);
}

int sauvegarder_partie(const Partie *p, const char *fichier) {
    if (!p || !fichier) return 0;
    char tmp[512];
    snprintf(tmp, sizeof tmp, "%s.tmp", fichier);
    FILE *f = fopen(tmp, "w");
    if (!f) return 0;

    fprintf(f, "%s\n%d %d\n", ENTETE, p->mode, p->tour);
    for (int k = 0; k < 2; k++) {
        const Joueur *j = &p->joueurs[k];
        fprintf(f, "%d\n", j->est_ordinateur);
        for (int i = 0; i < NB_BATEAUX; i++) {
            const Bateau *b = &j->flotte[i];
            char nom[sizeof b->nom];
            strncpy(nom, b->nom, sizeof nom - 1);
            nom[sizeof nom - 1] = '\0';
            for (char *s = nom; *s; s++) if (*s == ';' || *s == '\n') *s = ',';
            fprintf(f, "%s;%d %d %d %d %d %d\n", nom, b->taille, b->ligne, b->colonne,
                    b->horizontal, b->touches, b->coule);
        }
        for (int l = 0; l < TAILLE; l++) {
            fwrite(j->tirs[l], 1, TAILLE, f);
            fputc('\n', f);
        }
    }
    int n = 0;
    for (const Cible *c = p->cibles_ia.debut; c; c = c->suivant) n++;
    fprintf(f, "%d\n", n);
    for (const Cible *c = p->cibles_ia.debut; c; c = c->suivant) fprintf(f, "%d %d\n", c->ligne, c->colonne);

    n = 0;
    for (const NoeudHisto *h = p->histo.tete; h; h = h->suivant) n++;
    fprintf(f, "%d\n", n);
    for (const NoeudHisto *h = p->histo.tete; h; h = h->suivant) ecrire_coup(f, &h->coup);

    n = 0;
    for (const NoeudPile *s = p->annulations.sommet; s; s = s->suivant) n++;
    fprintf(f, "%d\n", n);
    for (const NoeudPile *s = p->annulations.sommet; s; s = s->suivant) ecrire_coup(f, &s->coup);

    int ok = !ferror(f);
    if (fclose(f) != 0) ok = 0;
    if (!ok) { remove(tmp); return 0; }
    if (rename(tmp, fichier) != 0) {                
        remove(fichier);
        if (rename(tmp, fichier) != 0) { remove(tmp); return 0; }
    }
    return 1;
}

static int lire_coup(FILE *f, Coup *c) {
    return fscanf(f, "%d %d %d %d %d", &c->joueur, &c->ligne, &c->colonne, &c->resultat, &c->bateau_idx) == 5
        && (c->joueur == 0 || c->joueur == 1)
        && c->ligne >= 0 && c->ligne < TAILLE && c->colonne >= 0 && c->colonne < TAILLE
        && c->resultat >= 0 && c->resultat <= 2
        && c->bateau_idx >= -1 && c->bateau_idx < NB_BATEAUX;
}

static void liberer_listes(Partie *t) {
    while (t->histo.tete)        { NoeudHisto *n = t->histo.tete;        t->histo.tete = n->suivant;        free(n); }
    while (t->annulations.sommet){ NoeudPile  *n = t->annulations.sommet; t->annulations.sommet = n->suivant; free(n); }
    while (t->cibles_ia.debut)   { Cible      *n = t->cibles_ia.debut;    t->cibles_ia.debut = n->suivant;   free(n); }
    t->cibles_ia.fin = NULL;
    t->histo.taille = 0;
    t->annulations.taille = 0;
}

static int lire_joueur(FILE *f, Joueur *j) {
    memset(j, 0, sizeof *j);
    for (int l = 0; l < TAILLE; l++)
        for (int c = 0; c < TAILLE; c++) { j->grille[l][c] = '~'; j->tirs[l][c] = '~'; }

    if (fscanf(f, "%d", &j->est_ordinateur) != 1) return 0;
    for (int i = 0; i < NB_BATEAUX; i++) {
        Bateau *b = &j->flotte[i];
        char fmt[32];
        snprintf(fmt, sizeof fmt, " %%%d[^;];%%d %%d %%d %%d %%d %%d", (int)sizeof b->nom - 1);
        if (fscanf(f, fmt, b->nom, &b->taille, &b->ligne, &b->colonne,
                   &b->horizontal, &b->touches, &b->coule) != 7) return 0;
        if (b->taille < 1 || b->taille > TAILLE) return 0;
        if (b->horizontal != 0 && b->horizontal != 1) return 0;
        if (b->touches < 0 || b->touches > b->taille) return 0;
        if (b->coule != 0 && b->coule != 1) return 0;
        if (b->ligne < 0 && b->colonne < 0) continue;           
        for (int k = 0; k < b->taille; k++) {                   
            int l = b->ligne + (b->horizontal ? 0 : k);
            int c = b->colonne + (b->horizontal ? k : 0);
            int l, c;
            if (b->horizontal) {
            l = b->ligne;
            c = b->colonne + k;
        } else {
         l = b->ligne + k;
         c = b->colonne;
         }
             
            j->grille[l][c] = 'B';
        }
    }
    for (int l = 0; l < TAILLE; l++) {
        char ligne[128];
        if (fscanf(f, "%127s", ligne) != 1 || (int)strlen(ligne) != TAILLE) return 0;
        for (int c = 0; c < TAILLE; c++) {
            if (ligne[c] != '~' && ligne[c] != 'X' && ligne[c] != 'O') return 0;
            j->tirs[l][c] = ligne[c];
        }
    }
    return 1;
}

int charger_partie(Partie *p, const char *fichier) {
    if (!p || !fichier) return 0;
    FILE *f = fopen(fichier, "r");
    if (!f) return 0;

    Partie t;                      
    memset(&t, 0, sizeof t);
    int ok = 1;
    char entete[64];

    if (fscanf(f, "%63s", entete) != 1 || strcmp(entete, ENTETE) != 0) ok = 0;
    if (ok && (fscanf(f, "%d %d", &t.mode, &t.tour) != 2 ||
               (t.mode != 1 && t.mode != 2) || (t.tour != 0 && t.tour != 1))) ok = 0;
    for (int k = 0; ok && k < 2; k++) ok = lire_joueur(f, &t.joueurs[k]);

    int n;
    
    if (ok && fscanf(f, "%d", &n) == 1 && n >= 0 && n <= TAILLE * TAILLE) {
        for (int i = 0; ok && i < n; i++) {
            int l, c;
            if (fscanf(f, "%d %d", &l, &c) != 2 || l < 0 || l >= TAILLE || c < 0 || c >= TAILLE) { ok = 0; break; }
            Cible *nv = calloc(1, sizeof *nv);
            if (!nv) { ok = 0; break; }
            nv->ligne = l; nv->colonne = c;
            if (t.cibles_ia.fin) t.cibles_ia.fin->suivant = nv; else t.cibles_ia.debut = nv;
            t.cibles_ia.fin = nv;
        }
    } else ok = 0;

    
    if (ok && fscanf(f, "%d", &n) == 1 && n >= 0 && n <= MAX_COUPS) {
        NoeudHisto **fin = &t.histo.tete;
        for (int i = 0; ok && i < n; i++) {
            NoeudHisto *nv = calloc(1, sizeof *nv);
            if (!nv) { ok = 0; break; }
            *fin = nv; fin = &nv->suivant; t.histo.taille++;
            if (!lire_coup(f, &nv->coup)) ok = 0;
        }
    } else ok = 0;

  
    if (ok && fscanf(f, "%d", &n) == 1 && n >= 0 && n <= MAX_COUPS) {
        NoeudPile **fin = &t.annulations.sommet;
        for (int i = 0; ok && i < n; i++) {
            NoeudPile *nv = calloc(1, sizeof *nv);
            if (!nv) { ok = 0; break; }
            *fin = nv; fin = &nv->suivant; t.annulations.taille++;
            if (!lire_coup(f, &nv->coup)) ok = 0;
        }
    } else ok = 0;

    fclose(f);
    if (!ok) { liberer_listes(&t); return 0; }
    *p = t;
    return 1;
}
