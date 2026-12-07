#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "structures.h"
#include "jeu.h"
#include "interface.h"
#include "sauvegarde.h"
#define FICHIER_SAUVEGARDE "sauvegarde.txt"

static int lire_choix(void) {
    char ligne[64];
    int choix;
    printf("Votre choix : ");
    if (fgets(ligne, sizeof(ligne), stdin) == NULL) return 4;   /* fin de saisie : quitter */
    if (sscanf(ligne, "%d", &choix) != 1) return 0;
    return choix;
}

static void afficher_menu(void) {
    printf("\n=================================\n");
    printf("      BATAILLE NAVALE\n");
    printf("=================================\n");
    printf("1. Jouer contre l'ordinateur\n");
    printf("2. Jouer a deux joueurs\n");
    printf("3. Charger une partie\n");
    printf("4. Quitter\n");
    printf("=================================\n");
}

static void nouvelle_partie(int mode) {
    Partie p;
    partie_init(&p, mode);
    preparer_partie(&p);
    jouer_partie(&p);
    partie_liberer(&p);
}

static void reprendre_partie(void) {
    Partie p;
    partie_init(&p, 1);
    if (!charger_partie(&p, FICHIER_SAUVEGARDE)) {
        printf("Impossible de charger '%s' (fichier absent ou invalide).\n",
               FICHIER_SAUVEGARDE);
        partie_liberer(&p);
        return;
    }
    printf("Partie chargee.\n");
    jouer_partie(&p);
    partie_liberer(&p);
}
int main(void) {
    srand((unsigned int)time(NULL));   /* une seule fois, pour l'IA */

    int choix;
    do {
        afficher_menu();
        choix = lire_choix();
        switch (choix) {
            case 1: nouvelle_partie(1); break;
            case 2: nouvelle_partie(2); break;
            case 3: reprendre_partie(); break;
            case 4: printf("Au revoir !\n"); break;
            default: printf("Choix invalide, entrez 1, 2, 3 ou 4.\n");
        }
    } while (choix != 4);

    return 0;
}
