#include <stdio.h>
#include <stdlib.h>
#include "pile.h"
void pile_init(Pile *p)
{
    p->sommet = NULL;
    p->taille = 0;
}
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
int pile_vide(const Pile *p)
{
    return (p->sommet == NULL);
}
void pile_liberer(Pile *p)
{
    Coup c;

    while (!pile_vide(p))
    {
        depiler(p, &c);
    }
}
