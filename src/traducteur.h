#ifndef ASSEMBLEUR_H
#define ASSEMBLEUR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define NB_MAX 10
#define TAILLE_MAX 32
#define NB_REGISTRE 32
#define MAX_ETIQUETTE 100

struct registres {
    int reg[NB_REGISTRE];
};


struct etiquette {
    char nom[20];
    int adresse;
};

extern int nbEtiquettes;
extern struct etiquette tableEtiquettes[MAX_ETIQUETTE];

int puissance(int nombre, int exposant);
char *passageHexa(const char *binaire);
void fichierBintoHexa(const char *fbinaire, char *fhexa);

char *conversionInstructionBin(char *instr);
char *registreBin(unsigned int n);
char *ajoutzeros(char *nb, int taillemax);
char *transfoNumSourc1(char *s);
char *IntStringBinaire(int valeur);
char *transfoValImm(char *s);
char *transfoNumSourc2(char *s);
int creationToken(char *ligne, char tabToken[NB_MAX][TAILLE_MAX]);
char *detectionImmReg(char *s);
void formatLDST(char *s, char *parenthese, char *S);
char *concatenation32bit(char *operation, char *rd, char *rn, char *imm, char *src2);

int detectionEtiquette(char *token);
void ajouterEtiquette(const char *nom, int adresse);
int trouverEtiquette(const char *nom);
void recupEtiquette(char *fassembleur);

char *assemblerLigne(char *ligne);
int fichierAsmVersBin(char *fassembleur, char *fbin);
int Traduction(char *nom_fichier);

#endif 
