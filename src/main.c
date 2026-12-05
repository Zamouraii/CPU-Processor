#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "verif_syntaxe.h"
#include "execution.h"
#include "traducteur.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage : %s <programme.asm>\n", argv[0]);
        return 1;
    }
    char *nom_fichier=argv[1];
    srand(time(NULL));
    FILE *f= fopen(nom_fichier, "r");
    if (!f){
        printf("Erreur : Impossible d'ouvrir %s\n", argv[1]);
        return 1;
    }
    int valide=0;
    if (verif_syntaxe_assembleur(f)){
        valide=1;
        fclose(f);
        printf("\n");
        Traduction(nom_fichier);
    }
    if (valide==1){
        FILE *f_Hexa=fopen("hexa.txt", "r");
        if (!f_Hexa) {
            printf("Erreur : Impossible d'ouvrir hexa.txt pour execution\n");
            return 1;
        }
        Execution_Programme(f_Hexa);
    }
    return 0;
}