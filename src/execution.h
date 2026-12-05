#ifndef EXECUTION_H
#define EXECUTION_H
#include <stdio.h>
#include <stdint.h>

typedef struct {
    int PC;
    int32_t Registres[32];
    int Z;
    int C;
    int N;
}Cpu;

char **Lire_Lignes_Fichier(FILE *fichier);
unsigned int Chaine_Hexa_To_Int(char Hexa[]);
void Stockage_Ligne_Memoire(char Hexa[], unsigned char M[], int *ligne);
void Initialiser_Cpu(Cpu *processeur);
int Executer_Instruction(Cpu *processeur, int Code_Op, int Dest, int Src_1, int Imm, int Src_2, unsigned char Memoire[]);
int Execution_Programme(FILE *f);

#endif