#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "jeu.h"
#include "file.h"
#include "ordinateur.h"
#include "grille.h"
#include "historique.h"
#include "pile.h"
#include "tirs.h"
#include "interface.h"
#include "sauvegarde.h"

#define FICHIER_SAUVEGARDE "sauvegarde.txt"

void partie_init(Partie *p, int mode) {
    initialiser_joueur(&p->joueurs[0]);
    initialiser_joueur(&p->joueurs[1]);
    p->joueurs[0].est_ordinateur = 0;
    p->joueurs[1].est_ordinateur = (mode == 1);
    p->mode = mode;
    p->tour = 0;
    histo_init(&p->histo);
    pile_init(&p->annulations);
    file_init(&p->cibles_ia);
}


void preparer_partie(Partie *p) {
    for (int i = 0; i < 2; i++) {
        if (p->joueurs[i].est_ordinateur) placer_flotte_aleatoire(&p->joueurs[i]);
        else saisir_placement(&p->joueurs[i]);
        if (p->mode == 2 && i == 0) ecran_passage_joueur();
    }
}

void partie_liberer(Partie *p) {
    histo_liberer(&p->histo);
    pile_liberer(&p->annulations);
    vider_file(&p->cibles_ia);
}

static void attendre_entree(void) {
    char tmp[64];
    printf("Appuyez sur Entree...");
    fgets(tmp, sizeof(tmp), stdin);
}

/* Lit l'action choisie : 'T', 'U', 'S' ou 'Q' */
static char lire_action(void) {
    char ligne[64];
    while (1) {
        printf("Action : (T)irer, (U)annuler, (S)auvegarder, (Q)uitter : ");
        if (fgets(ligne, sizeof(ligne), stdin) == NULL) return 'Q';
        char a = toupper((unsigned char)ligne[0]);
        if (a == 'T' || a == 'U' || a == 'S' || a == 'Q') return a;
        printf("Choix invalide.\n");
    }
}

static void annuler(Partie *p) {
    int nb = (p->mode == 1) ? 2 : 1;   
    if (p->annulations.taille < nb) {
        printf("Rien a annuler.\n");
        return;
    }
    for (int i = 0; i < nb; i++) annuler_dernier_coup(p);
    printf("Coup(s) annule(s).\n");
}

void jouer_partie(Partie *p) {
    while (1) {
        int att = p->tour;
        int def = 1 - att;

        if (p->joueurs[att].est_ordinateur) {
            tour_ordinateur(p);
        } else {
            if (p->mode == 2) ecran_passage_joueur();
            effacer_ecran();
            afficher_grilles(p, att);

            char action = lire_action();
            if (action == 'Q') return;
            if (action == 'S') {
                if (sauvegarder_partie(p, FICHIER_SAUVEGARDE))
                    printf("Partie sauvegardee.\n");
                else
                    printf("Erreur de sauvegarde.\n");
                attendre_entree();
                continue;
            }
            if (action == 'U') {
                annuler(p);
                attendre_entree();
                continue;
            }

            
            int l, c;
            if (!saisir_coordonnees(&l, &c)) continue;
            int r = tirer(p, att, l, c);
            if (r == -1) {
                printf("Case invalide ou deja visee.\n");
                attendre_entree();
                continue;
            }
            if (r == 0) printf("Manque\n");
            else if (r == 1) printf("Touche !\n");
            else printf("Coule !\n");
            attendre_entree();
        }

        
        if (partie_gagnee(&p->joueurs[def])) {
            effacer_ecran();
            afficher_grilles(p, 0);
            if (p->mode == 1)
                printf(att == 0 ? "Bravo, vous avez gagne !\n"
                                : "L'ordinateur a gagne.\n");
            else
                printf("Le joueur %d a gagne !\n", att + 1);
            attendre_entree();
            return;
        }
        p->tour = def;   
    }
}
