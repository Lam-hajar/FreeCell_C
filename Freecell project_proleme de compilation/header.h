#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#ifndef FCT_H_INCLUDED
#define FCT_H_INCLUDED
typedef struct{
	char figure;
	int num;
	char couleur;
}Carte;
typedef struct element{
	Carte *c;
	struct element *next;
}Pile;
Pile* createElement(Carte c);
void push(Pile **pil, Carte c);
Carte* pop(Pile **pil);
Carte* peek2(Pile *pil);
int peek(Pile *pil);
Carte creerCarte(char figure, int num, char couleur);
int figure(char fig1,char fig2);
int gain(Pile *zone3);
void afficherCartes(Pile *pile);
void afficherZone(Pile *zone[], int taille);
void deplacerzone1(Pile **pile_debut, Pile **pile_fin);
void deplacerzone2(Pile **pile_debut, Pile **pile_fin);
void deplacerzone3(Pile **pile_debut, Pile **pile_fin);
int verifierZone1(Pile **pile_debut, Pile **pile_fin);
int verifierZone2(Pile **pile_debut, Pile **pile_fin);
int estBloque(Pile *zone1[], Pile *zone2[], Pile *zone3[]);
void empilerzone1(Pile *zone1[], Carte *paquet, int taille);

#endif // PILES_H_INCLUDED
