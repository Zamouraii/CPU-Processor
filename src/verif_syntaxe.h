#ifndef VERIF_SYNTAXE_H
#define VERIF_SYNTAXE_H
#define MAX_TOKENS 132000
#include <stdio.h>

typedef enum {
    TYPE_INSTRUCTION,
    TYPE_REGISTRE,    
    TYPE_VALEUR_IMMEDIAT,    
    TYPE_VIRGULE,     
    TYPE_ETIQ_AVANT,       
    TYPE_ETIQ_APRES, 
    TYPE_ADRESSE_AVEC_DECALAGE, 
    TYPE_FIN_LIGNE,   
    TYPE_ERREUR 
} TokenType;

typedef struct {
    TokenType type;
    char valeur[64];
    int ligne;
} Token;

int in_tab(char *mot, const char **tab);
int est_un_nombre(char *s);
int est_une_etiq_avant(char *mot);
int est_adresse_avec_decalage(char *mot);
TokenType type_mot(char mot[]);
Token **Lexer(FILE *fichier);
int match(Token **Tokens, int *i, TokenType expected);
int verifier_syntaxe(Token **Tokens);
int verif_syntaxe_assembleur(FILE *fichier);

#endif