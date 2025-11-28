#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
typedef struct{
	char figure;
	int num;
	char couleur;
}Carte;
typedef struct element{
	Carte *c;
	struct element *next;
}Pile;
// les differents fcts de la pile
Pile* createElement(Carte c) {
    Pile *newElement = (Pile*)malloc(sizeof(Pile));
    if (newElement != NULL) {
       newElement->c = (Carte*)malloc(sizeof(Carte));
        if (newElement->c != NULL) {
            newElement->c->figure = c.figure;
            newElement->c->num = c.num;
            newElement->c->couleur = c.couleur;
            newElement->next = NULL;
        } else {
            free(newElement);
            newElement = NULL;
        }
    }
    return newElement;
}
void push(Pile **pil, Carte c){
    Pile *newElement;
    newElement = createElement(c);
    if (newElement != NULL) {
        newElement->next = *pil;
        *pil = newElement;
    } else {
        // GÃ©rer le cas oÃ¹ la crÃ©ation du nouvel Ã©lÃ©ment a Ã©chouÃ©
        printf("Erreur lors de la crÃ©ation de l'Ã©lÃ©ment.\n");
    }
}
Carte* pop(Pile **pil) {
    if (*pil == NULL) return NULL;
    Pile *tmp = *pil;
    *pil = (*pil)->next;
    Carte *carte = tmp->c;
    free(tmp);
    return carte;}
Carte* peek2(Pile *pil){
if(pil == NULL || pil->c == NULL) return NULL;//cas particulier
return pil->c;
}

int peek(Pile *pil){
if(pil == NULL || pil->c == NULL) return -1;//cas particulier
return pil->c->num;
}
char fig(Pile *pil){
	if(pil==NULL) return -1;
return pil->c->figure;
}
// Fonction pour crÃ©er une nouvelle carte
Carte creerCarte(char figure, int num, char couleur) {
    Carte *nouvelleCarte = (Carte*)malloc(sizeof(Carte));
    if (nouvelleCarte != NULL) {
        nouvelleCarte->figure = figure;
        nouvelleCarte->num = num;
        nouvelleCarte->couleur = couleur;
    }
    return *nouvelleCarte;
}
//fonction de validite des figures
int figure(char fig1,char fig2){
    if((fig1==4 && (fig2==5 || fig2==6)) || (fig1==3 && (fig2==5 || fig2==6)) || (fig1==6 && (fig2==4 || fig2==3)) || (fig1==5 && (fig2==4 || fig2==3)))
	return 1;
	return 0;
}
int gain(Pile *zone3){
	Pile *pt=zone3;
	int i,c=0;
	for(i=1;i<5;i++){
		while(pt!=NULL && c!=13){
			c++;
			pt=pt->next;
		}
		if(c!=13) return 0;
	}
	return 1;
}
void afficherCartes(Pile *pile) {
    Pile *pt = pile;
    while (pt != NULL) {
        printf("Carte : %c-%d-%c\t", pt->c->figure, pt->c->num, pt->c->couleur);
        pt = pt->next;
    }
}
void afficherZone(Pile *zone[], int taille) {
    int i;
    for (i = 0; i < taille; i++) {
        printf("Colonne %d :\n", i + 1);
        if (zone[i] != NULL) {
            afficherCartes(zone[i]);
        } else {
            printf("Vide\n");
        }
        printf("\n");
    }
}
void deplacerzone1(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut==NULL) {
        printf("La case de debut est vide. Aucune carte a deplacer.\n");
        return;
    }

    if ( (peek2(*pile_debut)->couleur == peek2(*pile_fin)->couleur || peek2(*pile_debut)->num + 1 != peek2(*pile_fin)->num)) {
        printf("Impossible de deplacer la carte.\n");
        return;
    }
    push(pile_fin,*peek2(*pile_debut));
    pop(pile_debut);
    printf("La carte a ete deplacer avec succes dans la zone 1.\n");
    return ;
}
void deplacerzone2(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut==NULL) {
        printf("La case de debut est vide. Aucune carte a deplacer.\n");
        return;
    }

    if ( *pile_fin==NULL) {
    	 push(pile_fin,*peek2(*pile_debut));
         pop(pile_debut);
         printf("La carte a ete deplacer avec succes dans la zone 2.\n");
         return;
    }
    printf("Impossible de deplacer la carte.\n");
        return;
}
void deplacerzone3(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut == NULL) {
        printf("La case de depart est vide. Aucune carte a deplacer.\n");
        return;
    }

    if (*pile_fin == NULL) {
        if (peek2(*pile_debut)->num != 1) {
            printf("Impossible de deplacer la carte. La carte doit avoir le numero 1.\n");
            return;
        }
        push(pile_fin, *peek2(*pile_debut));
        pop(pile_debut);
        printf("La carte a ete deplacee avec succes dans la zone 3.\n");
        return;
    }

    if (*pile_fin != NULL && (peek2(*pile_debut)->num - 1 == peek2(*pile_fin)->num) && (peek2(*pile_debut)->figure == peek2(*pile_fin)->figure)) {
        push(pile_fin, *peek2(*pile_debut));
        pop(pile_debut);
        printf("La carte a ete deplacee avec succes dans la zone 3.\n");
        return;
    }

    printf("Impossible de deplacer la carte.\n");
}


int verifierZone1(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut==NULL) {
        return 0;
    }

    if ( (peek2(*pile_debut)->couleur == peek2(*pile_fin)->couleur || peek2(*pile_debut)->num + 1 != peek2(*pile_fin)->num)) {
        return 0;
    }
    return 1;
}
int verifierZone2(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut==NULL) {
        return 0;
    }

    if ( *pile_fin==NULL) {
         return 1;
    }
        return 0;
}
int verifierZone3(Pile **pile_debut, Pile **pile_fin) {
    if (*pile_debut==NULL) {
        return 0;
    }

    if ( *pile_fin==NULL) {
         return 1;
    }
     if ( *pile_fin!=NULL && (peek2(*pile_debut)->num - 1 == peek2(*pile_fin)->num) && (peek2(*pile_debut)->couleur == peek2(*pile_fin)->couleur) ) {
         return 1;
    }
        return 0;
}
int estBloque(Pile *zone1[], Pile *zone2[], Pile *zone3[]) {
    int i, j;

    // Vérification de la zone 1
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            if (i != j && zone1[i] != NULL && zone1[j] != NULL) {
                if (verifierZone1(&zone1[i], &zone1[j]) == 1) {
                    // Si au moins un déplacement est possible, ce n'est pas bloqué
                    return 0;
                }
            }
        }
    }

    // Vérification de la zone 2
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && zone2[i] != NULL && zone2[j] != NULL) {
                if (verifierZone2(&zone2[i], &zone2[j]) == 1) {
                    // Si au moins un déplacement est possible, ce n'est pas bloqué
                    return 0;
                }
            }
        }
    }

    // Vérification de la zone 3
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (i != j && zone3[i] != NULL && zone3[j] != NULL) {
                if (verifierZone3(&zone3[i], &zone3[j]) == 1) {
                    // Si au moins un déplacement est possible, ce n'est pas bloqué
                    return 0;
                }
            }
        }
    }

    // Si aucun déplacement n'est possible dans les trois zones, c'est bloqué
    return 1;
}
void empilerzone1(Pile *zone1[], Carte *paquet, int taille) {
    // Initialise le gÃ©nÃ©rateur de nombres alÃ©atoires avec srand(time(NULL))
    srand(time(NULL));
    int i;
    // MÃ©langer les cartes dans le paquet
    for (i = taille - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Carte temp = paquet[i];
        paquet[i] = paquet[j];
        paquet[j] = temp;
    }

    int pileIndex = 0;
    for (i = 0; i < taille; i++) {
        push(&zone1[pileIndex], paquet[i]);

        // IncrÃ©menter l'index de la pile
        pileIndex++;
        // RÃ©initialiser l'index de la pile Ã  0 lorsque nous atteignons la 8Ã¨me pile
        if (pileIndex == 8) {
            pileIndex = 0;
        }
    }
}
int main(){
	Carte cartes[52];
    int i;
    int index = 0;
   for (i = 1; i < 14; i++) {
            cartes[index]=creerCarte(6,i,'N');
            index++;
    }
    for (i = 1; i < 14; i++) {
            cartes[index]=creerCarte(5,i,'N');
            index++;
    }
    for (i = 1; i < 14; i++) {
            cartes[index]=creerCarte(3,i,'R');
            index++;
    }
    for (i = 1; i < 14; i++) {
            cartes[index]=creerCarte(4,i,'R');
            index++;
    }
	Pile *zone1[8];
    Pile *zone2[4];
    Pile *zone3[4];
    zone1[0]=NULL;zone1[1]=NULL;zone1[2]=NULL;zone1[3]=NULL;zone1[4]=NULL;zone1[5]=NULL;zone1[6]=NULL;zone1[7]=NULL;
    zone2[0]=NULL;zone2[1]=NULL;zone2[2]=NULL;zone2[3]=NULL;
    zone3[0]=NULL;zone3[1]=NULL;zone3[2]=NULL;zone3[3]=NULL;
    empilerzone1(zone1, cartes, 52);

     printf("------------------------------------Zone 1------------------------------------\n");
    afficherZone(zone1,8);

    printf("------------------------------------Zone 2------------------------------------\n");
    afficherZone(zone2,4);

    printf("------------------------------------Zone 3------------------------------------\n");
    afficherZone(zone3,4);
    for(i=1;i<9;i++){
    	printf("\n %d represenste la colonne %d de la zone 1",i,i);
	}
	for(;i<13;i++){
    	printf("\n %d represenste la colonne %d de la zone 2",i,i-8);
	}
	for(;i<17;i++){
    	printf("\n %d represenste la colonne %d de la zone 3",i,i-12);
	}
	int a,b;
    while(gain(*zone3)!=1 ){

    	do{
    		printf("\n Entrer la colonne de depart :");
    		scanf("%d",&a);
    		printf("\n Entrer la colonne d'arrivee :");
    		scanf("%d",&b);
		}while(a<1 || a>16 || b<1 ||b>16);
		if(a>=1 && a<=8){
			if(b>=1 && b<=8) deplacerzone1(&zone1[a-1],&zone1[b-1]);
			else if(b>=9 && b<=12) deplacerzone2(&zone1[a-1],&zone2[b-9]);
			else if(b>=13 && b<=16) deplacerzone3(&zone1[a-1],&zone3[b-13]);
		}
		if(a>=9 && a<=12){
			if(b>=1 && b<=8) deplacerzone1(&zone2[a-9],&zone1[b-1]);
			else if(b>=9 && b<=12) deplacerzone2(&zone2[a-9],&zone2[b-9]);
			else if(b>=13 && b<=16) deplacerzone3(&zone2[a-9],&zone3[b-13]);
		}
		if(a>=13 && a<=18){
			if(b>=1 && b<=8) deplacerzone1(&zone3[a-13],&zone1[b-1]);
			else if(b>=9 && b<=12) deplacerzone2(&zone3[a-13],&zone2[b-9]);
			else if(b>=13 && b<=16) deplacerzone3(&zone3[a-13],&zone3[b-13]);
		}
printf("------------------------------------Zone 1------------------------------------\n");
    afficherZone(zone1,8);

    printf("------------------------------------Zone 2------------------------------------\n");
    afficherZone(zone2,4);

    printf("------------------------------------Zone 3------------------------------------\n");
    afficherZone(zone3,4);
}
    		if(gain(*zone3)==1){
 	printf("       _.-;;-._\n");
    printf("'-..-'|   ||   |'-..-'\n");
    printf("'-..-'|_.-;;-._|\n");
    printf("'-..-'|   ||   |'-..-'\n");
    printf("      |_.-''-._|\n");
    printf("'-..-'          '-..-'\n");
    printf("    Felicitations!! %c\n",2);
    printf("    Vous avez reussi\n");
 }
 if (estBloque(zone1, zone2, zone3) == 1) {
    printf("  _____          __  __ ______    ______      ________ _____  \n");
    printf(" /\\    \\        /\\ \\_\\ \\\\   _ \\  /\\  ___\\    /\\_____  \\\\  __\\ \n");
    printf(" \\ \\ \\____    _\\ \\____ \\ \\  __ \\ \\ \\  __\\    \\/____\\  \\ \\  _-.\n");
    printf("  \\ \\_____\\  /\\_____\\\\ \\_\\ \\_\\ \\_\\ \\_____\\    /\\ /\\ \\  \\ \\_\\ \\_\\\n");
    printf("   \\/_____/  \\/_____/ \\/_/\\/_/\\/_/\\/_____/    \\/ \\ \\_\\  \\/_/\\/_/\n");
    printf("                                                  \\/_/\n");
    printf("  Le jeu est bloque. Aucun mouvement possible.\n");
}

	return 0;

}
