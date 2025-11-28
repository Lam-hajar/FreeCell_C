#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include "fct.h"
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

