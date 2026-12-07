#include <stdio.h>
#include <stdlib.h>
#include "pile.h"

/* 1. Initialiser la pile */
void pile_init(Pile *p)
{
    if (p == NULL)
        return;

    p->sommet = NULL;
    p->taille = 0;
}

/* 2. Ajouter un coup au sommet de la pile */
int empiler(Pile *p, Coup coup)
{
    NoeudPile *nouveau;

    if (p == NULL)
        return 0;

    nouveau = malloc(sizeof(NoeudPile));

    if (nouveau == NULL)
        return 0;

    nouveau->coup = coup;
    nouveau->suivant = p->sommet;

    p->sommet = nouveau;
    p->taille++;

    return 1;
}

/* 3. Retirer le dernier coup ajoute */
int depiler(Pile *p, Coup *coup)
{
    NoeudPile *temporaire;

    if (p == NULL || coup == NULL || pile_vide(p))
        return 0;

    temporaire = p->sommet;

    *coup = temporaire->coup;

    p->sommet = temporaire->suivant;

    free(temporaire);

    p->taille--;

    return 1;
}

/* 4. Verifier si la pile est vide */
int pile_vide(const Pile *p)
{
    if (p == NULL)
        return 1;

    return p->sommet == NULL;
}

/* 5. Liberer toute la pile */
void pile_liberer(Pile *p)
{
    Coup coup;

    if (p == NULL)
        return;

    while (!pile_vide(p))
    {
        depiler(p, &coup);
    }

    p->taille = 0;
}
