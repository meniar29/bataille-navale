#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "interface.h"
#include "grille.h"

#if defined(_WIN32) || defined(SANS_COULEUR)
#define ROUGE ""
#define BLEU  ""
#define VERT  ""
#define FIN   ""
#else
#define ROUGE "\033[31m"
#define BLEU  "\033[34m"
#define VERT  "\033[32m"
#define FIN   "\033[0m"
#endif

static int lire_ligne(char *buf, int taille) {
    if (!fgets(buf, taille, stdin)) return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    else { int ch; while ((ch = getchar()) != '\n' && ch != EOF); }   
    return 1;
}

void effacer_ecran(void) {
#ifdef _WIN32
    system("cls");
#else
    printf("\033[2J\033[H");
    fflush(stdout);
#endif
}

static void nom_joueur(const Partie *p, int k, char *buf, size_t n) {
    if (p->joueurs[k].est_ordinateur) snprintf(buf, n, "Ordinateur");
    else if (p->mode == 1)            snprintf(buf, n, "Vous");
    else                              snprintf(buf, n, "Joueur %d", k + 1);
}

static int restants(const Joueur *j) {
    int r = 0;
    for (int i = 0; i < NB_BATEAUX; i++) if (!j->flotte[i].coule) r++;
    return r;
}

static void cellule(char ch) {
    switch (ch) {
    case 'X': printf(ROUGE "X" FIN " "); break;
    case 'O': printf(BLEU  "O" FIN " "); break;
    case 'B': printf(VERT  "B" FIN " "); break;
    default:  printf("~ ");              break;
    }
}

static void entete_colonnes(void) {
    printf("  ");
    for (int c = 0; c < TAILLE; c++) printf("%-2d", c + 1);
}

void afficher_grilles(const Partie *p, int joueur) {
    if (joueur < 0 || joueur > 1) joueur = 0;
    const Joueur *moi = &p->joueurs[joueur];
    const Joueur *adv = &p->joueurs[1 - joueur];
    char nom_moi[32], nom_adv[32], gauche[64], droite[64];

    nom_joueur(p, joueur, nom_moi, sizeof nom_moi);
    nom_joueur(p, 1 - joueur, nom_adv, sizeof nom_adv);
    if (p->mode == 1) {
        snprintf(gauche, sizeof gauche, "VOS BATEAUX");
        snprintf(droite, sizeof droite, "FLOTTE ADVERSE");
    } else {
        snprintf(gauche, sizeof gauche, "BATEAUX DE %s", nom_moi);
        snprintf(droite, sizeof droite, "TIRS SUR %s", nom_adv);
    }

    int largeur = 2 + 2 * TAILLE;                       
    printf("\n  %-*s    %s\n", largeur, gauche, droite);
    entete_colonnes(); printf("    "); entete_colonnes(); printf("\n");

    for (int l = 0; l < TAILLE; l++) {
        printf("%c ", 'A' + l);
        for (int c = 0; c < TAILLE; c++) {
            char ch = moi->tirs[l][c];                 
           if (ch != 'X' && ch != 'O') {
           if (moi->grille[l][c] == 'B')
           ch = 'B';
           else
          ch = '~';
       }

            cellule(ch);
        }
        printf("    %c ", 'A' + l);
        for (int c = 0; c < TAILLE; c++) cellule(adv->tirs[l][c]);
        printf("\n");
    }
    printf("\n  B = bateau   X = touche   O = manque   ~ = inconnu\n");
    printf("  Bateaux restants : %s %d/%d  |  %s %d/%d\n",
           nom_moi, restants(moi), NB_BATEAUX, nom_adv, restants(adv), NB_BATEAUX);
}

int saisir_coordonnees(int *l, int *c) {
    char buf[64];
    while (1) {
        printf("Case a viser (ex: B5)  [U = annuler, S = sauvegarder, Q = quitter] : ");
        fflush(stdout);
        if (!lire_ligne(buf, sizeof buf)) return SAISIE_ERREUR;

        char *s = buf;
        while (isspace((unsigned char)*s)) s++;
        size_t len = strlen(s);
        while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
        if (len == 0) continue;

        if (len == 1) {                                  
            switch (toupper((unsigned char)s[0])) {
            case 'U': return SAISIE_ANNULER;
            case 'S': return SAISIE_SAUVER;
            case 'Q': return SAISIE_QUITTER;
            }
            printf("  -> Saisie invalide. Exemple : B5\n");
            continue;
        }

        if (!isalpha((unsigned char)s[0])) { printf("  -> Commencez par une lettre (A-%c).\n", 'A' + TAILLE - 1); continue; }
        int ligne = toupper((unsigned char)s[0]) - 'A';
        char *reste = s + 1;
        while (isspace((unsigned char)*reste)) reste++;
        if (!isdigit((unsigned char)*reste)) { printf("  -> Il faut un numero de colonne (1-%d).\n", TAILLE); continue; }
        char *fin;
        long col = strtol(reste, &fin, 10);
        if (*fin != '\0') { printf("  -> Saisie invalide. Exemple : B5\n"); continue; }
        col--;
        if (ligne < 0 || ligne >= TAILLE || col < 0 || col >= TAILLE) {
            printf("  -> Case hors de la grille (lettre A-%c, nombre 1-%d).\n", 'A' + TAILLE - 1, TAILLE);
            continue;
        }
        *l = ligne;
        *c = (int)col;
        return SAISIE_OK;
    }
}

int saisir_choix(int min, int max) {
    char buf[64];
    while (1) {
        printf("Votre choix : ");
        fflush(stdout);
        if (!lire_ligne(buf, sizeof buf)) return -1;
        char *fin;
        long v = strtol(buf, &fin, 10);
        if (fin != buf && *fin == '\0' && v >= min && v <= max) return (int)v;
        printf("  -> Entrez un nombre entre %d et %d.\n", min, max);
    }
}

void attendre_entree(void) {
    char buf[64];
    printf("Appuyez sur Entree pour continuer...");
    fflush(stdout);
    lire_ligne(buf, sizeof buf);
}

static void afficher_ma_grille(const Joueur *j) {
    printf("\n  VOTRE FLOTTE\n");
    entete_colonnes(); printf("\n");
    for (int l = 0; l < TAILLE; l++) {
        printf("%c ", 'A' + l);
        for (int c = 0; c < TAILLE; c++){
            if (j->grille[l][c] == 'B')
            cellule('B');
            else
             cellule('~');
       }
        printf("\n");
}
}

static int saisir_orientation(void) {
    char buf[64];
    while (1) {
        printf("Orientation (H = horizontal, V = vertical) : ");
        fflush(stdout);
        if (!lire_ligne(buf, sizeof buf)) return -1;
        char *s = buf;
        while (isspace((unsigned char)*s)) s++;
        char o = (char)toupper((unsigned char)*s);
        if (o == 'H') return 1;
        if (o == 'V') return 0;
        printf("  -> Tapez H ou V.\n");
    }
}

void saisir_placement(Joueur *j) {
    effacer_ecran();
    printf("=== Placement des bateaux ===\n");
    printf("1. Placement aleatoire\n2. Placement manuel\n");
    int mode = saisir_choix(1, 2);
    if (mode != 2) {                      
        placer_flotte_aleatoire(j);
        afficher_ma_grille(j);
        attendre_entree();
        return;
    }

    for (int i = 0; i < NB_BATEAUX; i++) {
        int place = 0;
        while (!place) {
            effacer_ecran();
            afficher_ma_grille(j);
            printf("\nPlacez : %s (%d cases)\n", j->flotte[i].nom, j->flotte[i].taille);
            printf("Case de depart (ex: B5) : ");
            int l, c;
            int s = saisir_coordonnees(&l, &c);
            if (s == SAISIE_ERREUR) { placer_flotte_aleatoire(j); return; }
            if (s != SAISIE_OK) {
                printf("  -> Entrez une case, pas une commande.\n");
                attendre_entree();
                continue;
            }
            int h = saisir_orientation();
            if (h < 0) { placer_flotte_aleatoire(j); return; }
            if (placer_bateau(j, i, l, c, h)) place = 1;
            else {
                printf("  -> Placement impossible (hors grille ou chevauchement).\n");
                attendre_entree();
            }
        }
    }
    effacer_ecran();
    afficher_ma_grille(j);
    printf("\nFlotte placee.\n");
    attendre_entree();
}

void ecran_passage_joueur(void) {
    effacer_ecran();
    printf("\n\n  Passez l'ordinateur au joueur suivant.\n");
    printf("  (l'ecran est efface pour cacher la grille)\n\n");
    attendre_entree();
}
