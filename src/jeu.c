#include <stdio.h>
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

static void annuler(Partie *p) {
    int nb;
    if (p->mode == 1)
    nb = 2;
    else
    nb = 1;
    if (p->annulations.taille < nb) {
        printf("Rien a annuler.\n");
        return;
    }
    for (int i = 0; i < nb; i++) annuler_dernier_coup(p);
    printf("Coup(s) annule(s).\n");
}

void jouer_partie(Partie *p) {
    int passage = 1;  

    while (1) {
        int att = p->tour;
        int def = 1 - att;

        if (p->joueurs[att].est_ordinateur) {
            tour_ordinateur(p);
            attendre_entree();
        } else {
            if (p->mode == 2 && passage) ecran_passage_joueur();
            passage = 0;
            effacer_ecran();
            afficher_grilles(p, att);

            int l = 0, c = 0;
            int s = saisir_coordonnees(&l, &c);

            if (s == SAISIE_ERREUR || s == SAISIE_QUITTER) return;

            if (s == SAISIE_SAUVER) {
                if (sauvegarder_partie(p, FICHIER_SAUVEGARDE))
                    printf("Partie sauvegardee dans %s.\n", FICHIER_SAUVEGARDE);
                else
                    printf("Erreur de sauvegarde.\n");
                attendre_entree();
                continue;
            }
            if (s == SAISIE_ANNULER) {
                annuler(p);
                attendre_entree();
                passage = 1;   
                continue;
            }

            
            int r = tirer(p, att, l, c);
            if (r == -1) {
                printf("Case deja visee ou invalide.\n");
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
            if (p->mode == 1) {
            if (att == 0)
            printf("\nBravo, vous avez gagne !\n");
            else
            printf("\nL'ordinateur a gagne.\n");
           } 
        else {
           printf("\nLe joueur %d a gagne !\n", att + 1);
           }
            attendre_entree();
            return;
        }
        p->tour = def;
        passage = 1;
    }
}



