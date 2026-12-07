
#include <stdio.h>
#include <stdlib.h>
#include "pile.h"

/* Initialiser la pile */
void pile_init(Pile *p)
{
    p->sommet = NULL;
    p->taille = 0;
}

/* Ajouter un coup au sommet de la pile */
int empiler(Pile *p, Coup c)
{
    NoeudPile *nouveau = malloc(sizeof(NoeudPile));

    if (nouveau == NULL)
    {
        return 0;
    }

    nouveau->coup = c;
    nouveau->suivant = p->sommet;

    p->sommet = nouveau;
    p->taille++;

    return 1;
}

/* Retirer le dernier coup */
int depiler(Pile *p, Coup *c)
{
    if (pile_vide(p))
    {
        return 0;
    }

    NoeudPile *temp = p->sommet;

    *c = temp->coup;

    p->sommet = temp->suivant;
    p->taille--;

    free(temp);

    return 1;
}

/* Vérifier si la pile est vide */
int pile_vide(const Pile *p)
{
    return (p->sommet == NULL);
}

/* Libérer toute la pile */
void pile_liberer(Pile *p)
{
    Coup c;

    while (!pile_vide(p))
    {
        depiler(p, &c);
    }
}
