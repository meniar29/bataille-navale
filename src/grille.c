#include <stdio.h>
#include <stdlib.h>
#include "grille.h"

void initialiser_joueurs(joueur *j){
int i,k;
for(i=0;i<TAILLE;i++){
for(k=0;k<TAILLE;k++){
j->grille[i][k]="~";
j->tirs[i][k]="~";
}
}
j->est_ordinateur=0;
strcpy(j->flotte[0].nom,"porte_avions");
j->flotte[0].taille=5;
strcpy(j->flotte[1].nom,"croiseur");
j->flotte[1].taille=4;
strcpy(j->flotte[2].nom,"contre_torpilleur");
j->flotte[2].taille=3;
strcpy(j->flotte[3].nom,"sous_marin");
j->flotte[3].taille=3;
strcpy(j->flotte[4].nom,"torpilleur");
j->flotte[4].taille=2;
for(i=0,i<NB_BATEAUX;i++){
j->flotte[i].ligne=-1;
j->flotte[i].colonne=-1;
j->flotte[i].horizontal=1;//les bateaux sont horizontale par defaut
j->flotte[i].touches=-1;
j->flotte[i].coule=-1;
}
}


/* Vérifier si une position est valide */
int placement_valide(const Joueur *j, int ligne, int colonne,
                    int taille, int horizontal)
{
    int i;

    if (taille <= 0 || ligne < 0 || ligne >= TAILLE ||
        colonne < 0 || colonne >= TAILLE)
        return 0;

    if (horizontal == 1)
    {
        if (colonne + taille > TAILLE)
            return 0;

        for (i = 0; i < taille; i++)
        {
            if (j->grille[ligne][colonne + i] != '~')
                return 0;
        }
    }
    else
    {
        if (ligne + taille > TAILLE)
            return 0;

        for (i = 0; i < taille; i++)
        {
            if (j->grille[ligne + i][colonne] != '~')
                return 0;
        }
    }

    return 1;
}
void placer_bateau(joueur *j,int idx,int l,int c,int horiz){
int i;
if(placement_valide(j,j->flotte[idx],l,c,horiz){
j->flotte[idx].colonne=c;
j->flotte[idx].ligne=l;
j->flotte[idx].horizontal=horiz;
j->flotte[idx].touches=0;
j->flotte[idx].coule=0;
for(i=0;i<j->flotte[idx].taille;i++){
if(horiz) j->grille[l][c+i]=B;
if(!horiz) j->grille[l+i][c]=B;
}
printf("le bateaux est ajouter avec succées");
}
else printf("le placement n'est pas valide");
}

void placer_flotte_aleatoire(joueur*j){
int i,l,c,h;
for(i=0;i<NB_BATEAUX;i++){
do{
l=rand()%TAILLE;
c=rand()%TAILLE;
h=rand()%2;
} while(!(placement_valide(j,j->flotte[i],l,c,h)))
placer_bateau(j,i,l,c,h);
}
}

void histo_init(historique*h){
h->tete=Null;
h->taille=0;
}
int histo_ajouter(Historique *h,Coup c){  // insertion en tete
NoeudHisto *p;
p=malloc(sizeof(NoeudHisto));
if(!p) return 0;
p->coup=c;
p->suivant=h->tete;
h->tete=p;
h->taille++;
}
int histo_retirer_dernier(Historique *h,Coup *c){   // supprimer la tete de Historique
NoeudHisto *p;
if(h->tete==NULL) return 0;
p=h->tete;
if(c!=NULL) *c=p->coup;
h->tete=p->suivant;
free(p);
h->taille--;
return 1;
}
void histo_afficher(const Historique *h,int n){
NoeudHisto *p;
int v;
Historique *q=h;
p=q->tete;
if(n>=taille){
while(p!=NULL){
printf("%d",p->coup);
p=p->suivant;
}
else{
while(p!=NULL && v<=n){
printf("%d",p->coup);
p=p->suivant;
v++;
}
}
}
}
void histo_liberer(Historique *h){
NoeudHisto *p=h->tete,*suiv;
while(p!=NULL){
suiv=p->suivant;
free(p);
p=suiv;
}
h->tete=NULL;
h->taille=0;
}
