#include "verif_syntaxe.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_TOKENS 132000 // on met 132000 car on peut avoir au max 16384 lignes dans le code et il y a au max 8 tokens par ligne

//listes qui permettent de vérifier la validité d'un code
const char *instructions[] = {"stb", "sth", "stw", "ldb", "ldh", "ldw", "or", "and", "xor", "add", "sub", "mul", "div", "shr", "rnd", "jmp", "jzs", "jzc", "jcs", "jcc", "jns", "jnc", "in", "out", "hlt",NULL};
const char *registres[] = {"r0",  "r1",  "r2",  "r3",  "r4",  "r5",  "r6",  "r7","r8",  "r9",  "r10", "r11", "r12", "r13", "r14", "r15","r16", "r17", "r18", "r19", "r20", "r21", "r22", "r23","r24", "r25", "r26", "r27", "r28", "r29", "r30", "r31",NULL};

//On regroupe les instruction qui utilisent la même syntaxe :
const char *store[] = {"stb", "sth", "stw",NULL};
const char *load[] = {"ldb", "ldh", "ldw",NULL};
const char *operations[]={"or", "and", "xor", "add", "sub", "mul", "div", "shr", "rnd", NULL};
const char *jmp[]={"jmp", "jzs", "jzc", "jcs", "jcc", "jns", "jnc", NULL};
const char *entree_sortie[]={"in", "out", NULL};
const char *hlt[]={"hlt", NULL};


int in_tab(char *mot, const char **tab){ 
    for (int i=0; tab[i]; i++){
        if(strcmp(mot, tab[i])==0) return 1;
    }
    return 0;
}


int est_un_nombre(char *s) {
    if (!s || s[0] == '\0') return 0;
    int i = 0;
    if (s[i] != '#') return 0;
    i++;
    if (s[i] == 'h'){
        i++;
        for (; s[i] != '\0'; i++){
            if (!isdigit(s[i]) && s[i]<'A' && s[i]>'F') return 0;
        }
        if (strlen(s+2)>4) return 0;
    }
    else {
        if (s[i] == '-' || s[i] == '+') i++;
        for (; s[i] != '\0'; i++){
            if (!isdigit(s[i])) return 0;
        }
    }
    return 1;
}

int est_une_etiq_avant(char *mot) {
    int taille = strlen(mot);
    if (taille < 2) return 0;
    if (mot[taille - 1] == ':') return 1;
    return 0;
}

int est_adresse_avec_decalage(char *mot){
    if (mot[0] != '(') return 0;
    char *parenthese_fermante = strchr(mot, ')'); //strchr renvoie l'adresse de la la première occurence de ')'
    if (parenthese_fermante == NULL) return 0;
    // extraction du registre entre parenthèses
    int len_reg = parenthese_fermante - (mot + 1);
    char reg_interne[10];
    if (len_reg > 5 || len_reg < 2) return 0;
    strncpy(reg_interne, mot + 1, len_reg);
    reg_interne[len_reg] = '\0';
    if (!in_tab(reg_interne, registres)) return 0;
    // Vérifier ce qu'il y a après la parenthèse
    char *suffixe = parenthese_fermante + 1;
    if (strlen(suffixe) == 0) return 0;
    // S est soit un registre soit un nombre
    if (in_tab(suffixe, registres)) return 1;
    if (est_un_nombre(suffixe)) return 1;
    return 0;
}

TokenType type_mot(char mot[]){
    if (in_tab(mot, instructions)) return TYPE_INSTRUCTION;
    if (in_tab(mot, registres)) return TYPE_REGISTRE;
    if (mot[0]=='#' && est_un_nombre(mot)) return TYPE_VALEUR_IMMEDIAT;
    if (mot[0]==',') return TYPE_VIRGULE;
    if (est_adresse_avec_decalage(mot)) return TYPE_ADRESSE_AVEC_DECALAGE;
    if (est_une_etiq_avant(mot)) return TYPE_ETIQ_AVANT;
    if (mot[0]=='\n') return TYPE_FIN_LIGNE;
    return TYPE_ERREUR;
}

Token **Lexer(FILE *fichier){
    Token **Tokens=malloc(sizeof(Token*)*MAX_TOKENS);
    if (!Tokens) return NULL;
    int token_count = 0;
    int ligne_actuelle = 1;
    char mot_buffer[64];
    int i = 0;
    int c;
    while ((c = fgetc(fichier)) != EOF && token_count <MAX_TOKENS-1) {
        if (c==' '|| c == ',' || c == ';' || c=='\n') {
            if (i > 0) {                        // si on a déja un mot en cours on le stock
                mot_buffer[i] = '\0';
                Token *t=malloc(sizeof(Token));
                t->type=type_mot(mot_buffer);
                strcpy(t->valeur, mot_buffer);
                t->ligne=ligne_actuelle;
                Tokens[token_count++]=t;
                i = 0;
            }
            if(c==',' || c=='\n'){              // gère le cas de la virgule ou du saut de ligne
                char sep[] = {c, '\0'};
                Token *t=malloc(sizeof(Token));
                t->type=type_mot(sep);
                strcpy(t->valeur, sep);
                t->ligne=ligne_actuelle;
                Tokens[token_count++]=t;
                if (c == '\n') ligne_actuelle++;
            }
            if (c==';'){                       //ignore les commentaires
                if (i > 0) {
                mot_buffer[i] = '\0';
                Token *t = malloc(sizeof(Token));
                strcpy(t->valeur, mot_buffer);
                t->type = type_mot(mot_buffer);
                t->ligne = ligne_actuelle;
                Tokens[token_count++] = t;
                i = 0;
            }
                while((c=fgetc(fichier))!=EOF && c!='\n');
                ungetc('\n', fichier);
            }
        } 
        else{
            if (i<64) mot_buffer[i++]=(char)c;
        }
    }
    if (i > 0 && token_count<MAX_TOKENS) {  // on stocke le dernier mot qui n'a pas pu être enregistré 
        mot_buffer[i] = '\0';
        Token *t = malloc(sizeof(Token));
        strcpy(t->valeur, mot_buffer);
        t->type = type_mot(mot_buffer);
        t->ligne = ligne_actuelle;
        Tokens[token_count++] = t;
    }
    Tokens[token_count]=NULL;
    return Tokens;
}

int match(Token **Tokens, int *i, TokenType expected) {  // i est pris en tant que pointeur pour pouvoir être incrémenter en dehors de la fonction
    if (Tokens[*i] == NULL || Tokens[*i]->type != expected) return 0;
    (*i)++;
    return 1;
}

int verifier_syntaxe(Token **Tokens){
    int i = 0; //parcourt Tokens
    int j = 0; //parcourt etiq_avant
    char etiq_avant[1000][64];
    while (Tokens[i] != NULL) {
        int ligne_erreur = Tokens[i]->ligne;
        if (in_tab(Tokens[i]->valeur, store)) {
            i++; // on passe l'instruction
            if (match(Tokens, &i, TYPE_ADRESSE_AVEC_DECALAGE) &&
                match(Tokens, &i, TYPE_VIRGULE) &&
                match(Tokens, &i, TYPE_REGISTRE) &&
                match(Tokens, &i, TYPE_FIN_LIGNE)) {
                continue;
            }
            else {
                printf("Erreur syntaxe ligne %d : Arguments de STORE invalides\n", ligne_erreur);
                return 0;
            }
        }
        else if (in_tab(Tokens[i]->valeur, load)) {
            i++;
            if (match(Tokens, &i, TYPE_REGISTRE) &&
                match(Tokens, &i, TYPE_VIRGULE) &&
                match(Tokens, &i, TYPE_ADRESSE_AVEC_DECALAGE) &&
                match(Tokens, &i, TYPE_FIN_LIGNE)) {
                continue;
                }
            else {
                printf("Erreur syntaxe ligne %d : Arguments de LOAD invalides\n", ligne_erreur);
                return 0;
            }
        }
        else if (in_tab(Tokens[i]->valeur, operations)) {
            i++;
            if (match(Tokens, &i, TYPE_REGISTRE) && 
                match(Tokens, &i, TYPE_VIRGULE) &&
                match(Tokens, &i, TYPE_REGISTRE) && 
                match(Tokens, &i, TYPE_VIRGULE) &&
                (match(Tokens, &i, TYPE_REGISTRE) || match(Tokens, &i, TYPE_VALEUR_IMMEDIAT)) &&
                match(Tokens, &i, TYPE_FIN_LIGNE)) {
                continue;
                }
                else {
                    printf("Erreur syntaxe ligne %d : Arguments de OPERATIONS invalides\n", ligne_erreur);
                    return 0;
                }
            }
            else if (in_tab(Tokens[i]->valeur, entree_sortie)) {
                i++;
                if (match(Tokens, &i, TYPE_REGISTRE)&&
                    match(Tokens, &i, TYPE_FIN_LIGNE)){
                        continue;
                    }
                else {
                    printf("Erreur syntaxe ligne %d : Arguments de in/out invalides\n", ligne_erreur);
                    return 0;
                }
            }
        
        else if (in_tab(Tokens[i]->valeur, jmp)) {
            i++;
            if (Tokens[i]->type==TYPE_ERREUR) Tokens[i]->type=TYPE_ETIQ_APRES;
            if ( (match(Tokens, &i, TYPE_ETIQ_APRES) || match(Tokens, &i, TYPE_VALEUR_IMMEDIAT) || match(Tokens, &i, TYPE_REGISTRE)) &&
                  match(Tokens, &i, TYPE_FIN_LIGNE)) {
                continue;
            }
            else {
                    printf("Erreur syntaxe ligne %d : Arguments de saut invalides\n", ligne_erreur);
                    return 0;
                }
        }

        // Gestion des étiquettes dans la marge ---
        else if (Tokens[i]->type == TYPE_ETIQ_AVANT) {  // on stocke les etiquettes dans un tableau pour ensuite tester si les autres etiquettes envoient à des adresses valides
            if(Tokens[i+1]->type == TYPE_FIN_LIGNE){ //on vérifie qu'une étiquette n'est jamais seule sur une ligne
                printf("Erreur : etiquette seule sur une ligne\n");
                return 0;
            }
            int l = 0;
            while (Tokens[i]->valeur[l] != ':' && Tokens[i]->valeur[l] != '\0' && l < 63) {
                etiq_avant[j][l] = Tokens[i]->valeur[l];
                l++;
            }
            etiq_avant[j][l] = '\0';
            j++;
            i++;
            continue;
        }

        // Gestion des lignes vides
        else if (Tokens[i]->type == TYPE_FIN_LIGNE) {
            i++;
            continue;
        }
        // Gestion de hlt
        else if (strcmp(Tokens[i]->valeur, "hlt")==0) {
            i++;
            if (Tokens[i]==NULL) break;
            else if (match(Tokens, &i, TYPE_FIN_LIGNE)) continue;
        }

        // Si on arrive ici c'est qu'il y a une erreur ---
        printf("Erreur de syntaxe ligne %d : sequence invalide pres de '%s'\n", ligne_erreur, Tokens[i]->valeur);
        return 0;
        }
    // on vérifie que les etiquettes après les sauts emmènent bien à une ligne
    for(int l=0; Tokens[l]!=NULL; l++){
        if (Tokens[l]->type==TYPE_ETIQ_APRES){
            int b=0;
            for (int k=0; k<j; k++){
                if (!strcmp(Tokens[l]->valeur, etiq_avant[k])) b=1;
            }
            if (!b){
                printf("etiquette_apres non valide, etiquette : [%s], ligne : %d\n", Tokens[l]->valeur, Tokens[l]->ligne);
                return 0;
            }
        }
    }
    // on vérifie qu'il n'y a pas de doublon d'étiquettes dans la marge
    for (int k=0; k<j; k++){
        for(int m=k+1; m<j; m++){
            if (strcmp(etiq_avant[k], etiq_avant[m])==0){
                printf("Erreur : Doublon d'etiquettes dans la marge\n");
                return 0;
            }
        }
    }
    int hlt=0;
    for (int cpt=0 ; Tokens[cpt]!=NULL ; cpt++){
        if (!strcmp(Tokens[cpt]->valeur, "hlt")) hlt=1;
    }
    if (!hlt){
            printf("Erreur, le programme ne contient pas hlt\n");
            return 0;
        }

    return 1;
}




int verif_syntaxe_assembleur(FILE *fichier){
    if (fichier==NULL){
        printf("Fichier nul ! arret\n");
        return 0;
    }
    printf("Analyse de la syntaxe...\n");
    Token **Tokens = Lexer(fichier);
    if (Tokens == NULL) {
        printf("erreur lors du chargement du Lexer\n");
        fclose(fichier);
        return 0;
    }
    if (verifier_syntaxe(Tokens)){
        printf("Succes ! Le programme est valide!\n");
        for (int j = 0 ; Tokens[j]!= NULL ; j++) {
            free(Tokens[j]);
        }
        free(Tokens);
        return 1;
    }
    else{
        printf("Echec lors de l'analyse syntaxique\n");
        fclose(fichier);
        for (int j = 0 ; Tokens[j]!= NULL ; j++){
            free(Tokens[j]);
        }
        free(Tokens);
        return 0;
    }
}