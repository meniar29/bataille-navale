#include <stdio.h>
#include <stdlib.h>
#include "structures.h"
#include "historique.h"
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
