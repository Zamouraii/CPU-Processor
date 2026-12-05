#include "execution.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include <ctype.h>
#include <time.h>


//Cette fonction lit le fichier hexadécimal et met chaque ligne dans un grand tableau
char **Lire_Lignes_Fichier(FILE *fichier){
    char **Tab_Lignes=malloc(sizeof(char *)*16385);  //on divise 65536 par 4 car 4 octets par ligne
    if (!Tab_Lignes) return NULL;
    char ligne[32];
    int i=0;
    while ((fscanf(fichier, "%s", ligne))!=EOF){
        Tab_Lignes[i]=malloc(32);
        if (!Tab_Lignes[i]) return NULL;
        strcpy(Tab_Lignes[i], ligne);
        i++;
    }
    Tab_Lignes[i]=NULL;
    return Tab_Lignes;
}

//on prend le type unsigned int car on met des octets non signés dans la memoire
unsigned int Chaine_Hexa_To_Int(char Hexa[]){       
    unsigned int nbre; 
    sscanf(Hexa, "%x" , &nbre); // %x permet de lire de l'héxadécimal
    return nbre;
}

//On prend une ligne écrite en héxadécimal et on la convertit en int et on la découpe en octets pour la stocker en mémoire
void Stockage_Ligne_Memoire(char Hexa[], unsigned char M[], int *ligne){
    int adresse = ((*ligne)++)*4; //si on en est à la ligne 4 on stocke en mémoire à partir de l'adresse 16 car chaque ligne contient 4 octets
    if (adresse + 3 >= 65536) {
        printf("Erreur : Programme trop long pour la mémoire !\n");
        return;
    }
    unsigned int instruction=Chaine_Hexa_To_Int(Hexa); //la mémoire prend des non signés
    unsigned char octet_1 = (instruction >> 24); //On décale notre instruction de 24 bits pour n'avoir que l'octet tout à gauche
    unsigned char octet_2 = (instruction >> 16) & 0xFF; //Aprés avoir décalé l'instruction, il reste des bits à gauche qu'on ne veut pas, donc on applique le "Et" logique avec 0xFF qui n'a que des 0 et 8 "1" à la fin
    unsigned char octet_3 = (instruction >> 8) & 0xFF;
    unsigned char octet_4 = instruction & 0xFF;
    M[adresse]=octet_1;
    M[adresse+1]=octet_2;
    M[adresse+2]=octet_3;
    M[adresse+3]=octet_4;
}
// Cette fonction nous permet d'initaliser notre processeur dans le main
void Initialiser_Cpu(Cpu *processeur){ 
    processeur->PC = 0;
    processeur->Z = 0;
    processeur->C = 0;
    processeur->N = 0;
    for (int i = 0; i < 32; i++) { //on met tous les registres à 0
        processeur->Registres[i] = 0;
    }
}

int Executer_Instruction(Cpu *processeur, int Code_Op, int Dest, int Src_1, int Imm, int Src_2, unsigned char Memoire[]){
    int val1=processeur->Registres[Src_1];
    int val2;
    if(Imm==1) val2=(int16_t)Src_2; //On s'occupe tout de suite de savoir si Src_2 est une valeur immédiate ou un registre
    else val2=processeur->Registres[(Src_2 & 0x1F)]; //(Ox1F=31="11111") on prend les 5 bits de poids faible
    int32_t res_final = 0; //ce sera la valeur qu'on mettra dans le registre Dest dans la majorité des cas
    int adresse = val1 + val2; 
    int adresse_store = processeur->Registres[Dest] + val2;
    //utilisation d'un switch pour gérer toutes les différentes instructions
    switch (Code_Op) //C ne fait pas de différence entre une valeur écrite en binaire et en décimal donc on peut mettre "case 16"
    { 
    case 0: // "or"
        res_final= val1 | val2;
        processeur->C=0;
        break;
    case 1: // "and"
        res_final= val1 & val2;
        processeur->C=0;
        break;
    case 2: // "xor"
        res_final= val1 ^ val2;
        processeur->C=0;
        break;
    case 3: { // "add"
        uint64_t res_u64= (uint64_t)(uint32_t)val1 + (uint64_t)(uint32_t)val2; //on convertit en unsigned int sur 64 bits pour gérer les cas de débordement et récupérer la retenue
        if (res_u64 > 0xFFFFFFFF) processeur->C = 1; // si il y a une retenue on met le bit C à 1
        else processeur->C = 0;
        res_final = (int32_t) res_u64; //on reconvertit sur 32 bits signés pour le registre
        break;
    }
    case 4: // "sub"
        if ((uint32_t)val1 < (uint32_t)val2) processeur->C = 1; //on aura uniquement si le nombre qu'on soustrait est plus grand que celui qui reçoit l'opération
        else processeur->C=0;
        res_final = val1-val2;
        break;
    case 5: // "mul"
        res_final=(val1 & 0xFFFF)*(val2 & 0xFFFF); //On garde seulement les 16 bits de poids faible 0xFFFF a 16 "1"
        processeur->C=0;
        break;
    case 6: // "div"
        if (val2 != 0) {
            res_final = val1 / val2;
        } else {
            printf("Erreur : Division par zero !\n");
            return 0;
        }
        processeur->C = 0;
        break;
    case 7: { // "shr"
        uint32_t val1_non_signe=(uint32_t)val1; //on a besoin d'un nombre non signé lorsqu'on lui applique un décalage pour que ce soit un décalage logique
        if (val2 > 0){
            if (val2 <= 32){
                processeur->C = (val1_non_signe>> (val2 - 1)) & 1; //On garde uniquement le dernier bit décalé pour C
            }
            else{
                processeur->C = 0; //si <32 alors le nombre vaudra 0 car il est codé sur 32 bits
            }
            res_final = (int32_t)(val1_non_signe >> val2);
        } 
        else {
            int decalage = -val2;
            if (decalage <= 32){
                processeur->C = (val1_non_signe >> (32 - decalage)) & 1; //On récupère le dernier bit qui va dispàraître en arrivant en position 33
            }
            else{
                processeur->C = 0;
            }
            res_final = val1_non_signe << decalage;
        }
        break;
    }
    case 12: // "ldb"
        if (adresse < 0 || adresse > 65535) {
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse);
        return 0;
        }
        res_final = (int32_t)(int8_t)Memoire[adresse]; //On passe l'octet en mémoire en type sugné puis on l'étend sur 32 bits pour l'adapter aux registres
        break;
    case 13: // "ldh"
        if (adresse < 0 || adresse+1 > 65535) {
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse);
        return 0;
        }
        int16_t mot_2_octets = ((uint16_t)Memoire[adresse] << 8) | ((uint16_t)(Memoire[adresse+1])); //On adapte le signe et on assemble les deux octets en décalant le premier et avec un "ou"
        res_final = (int32_t)mot_2_octets; //extension sur 32 bits
        break;
    case 14: // "ldw"
        if (adresse < 0 || adresse+3 > 65535) { //Même chose mais avec 4 octets à assembler
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse);
        return 0;
        }
        res_final = (int32_t)(((uint32_t)Memoire[adresse] << 24) | ((uint32_t)Memoire[adresse+1] << 16) | ((uint32_t)Memoire[adresse+2] << 8) | ((uint32_t)Memoire[adresse+3]));
        break;
    case 15: // "stb"
        res_final = val1; // pour les stores on sauvegarde val1, la valeur stockée avec store, pour pouvoir ensuite mettre à jour les registres d'état N et Z
        if (adresse_store < 0 || adresse_store > 65535) {
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse_store);
        return 0;
        }
        Memoire[adresse_store] = (uint8_t)(val1 & 0xFF); //on garde les 8 premiers bits et on passe en non signé pour la mémoire 
        Dest=0; // pour les stores on met Dest à 0 pour s'assurer qu'en sortant du switch, on ne change pas le reg[Dest]=res_final car on a déjà utilisé Dest on a plus rien à faire 
        break;
    case 16: // "sth"
        res_final = val1;
        if (adresse_store < 0 || adresse_store+1 > 65535) {
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse_store);
        return 0;
        }
        Memoire[adresse_store] = (uint8_t)((val1 >> 8) & 0xFF);
        Memoire[adresse_store+1] = (uint8_t)(val1 & 0xFF);
        Dest=0;
        break;
    case 17: // "stw"
        res_final = val1;
        if (adresse_store < 0 || adresse_store+3 > 65535) {
        printf("Accès mémoire hors limites (Adresse %d)\n", adresse_store);
        return 0;
        }
        Memoire[adresse_store] = (uint8_t)((val1 >> 24) & 0xFF);
        Memoire[adresse_store+1] = (uint8_t)((val1 >> 16) & 0xFF);
        Memoire[adresse_store+2] = (uint8_t)((val1 >> 8) & 0xFF);
        Memoire[adresse_store+3] = (uint8_t)(val1 & 0xFF);
        Dest=0;
        break;
    case 21: // "jmp"
        processeur->PC=val2; //on met à jour PC pour retourner à l'adresse voulue dans le prog
        Dest=0; // on s'assure qu'on ne change pas la valeur dans reg[Dest] par res_final initialisé à 0;
        break;
    case 22: // "jzs"
        if(processeur->Z==1) processeur->PC=val2;
        Dest=0;
        break;
    case 23: // "jzc"
        if(processeur->Z==0) processeur->PC=val2;
        Dest=0;
        break;
    case 24: // "jcs"
        if(processeur->C==1) processeur->PC=val2;
            Dest=0;
        break;
    case 25: // "jcc"
        if(processeur->C==0) processeur->PC=val2;
        Dest=0;
        break;
    case 26: // "jns"
        if(processeur->N==1) processeur->PC=val2;
        Dest=0;
        break;
    case 27: // "jnc"
        if(processeur->N==0) processeur->PC=val2;
        Dest=0;
        break;
    case 28: // "in"
        printf("Entrez une valeur : "); //intéraction avec l'utilisateur
        scanf("%d", &res_final);
        break;
    case 29: // "out"
        res_final = processeur->Registres[Dest];
        printf("Sortie : %d\n", res_final);
        Dest = 0; // "out" ne change pas le registre mais lis simplement une valeur, donc on met dest à 0 pour être sur qu'on ne change pas de registre en sortie de switch
        break;
    case 30: // "rnd"
        if (val2>val1){
             res_final= (rand() % (val2 - val1)) + val1;
        }
        else res_final = val1; // évite de diviser par 0
        break;
    case 31: // "hlt"
        printf("hlt atteint, fin du programme\n");
        return 0;
        break;

    default:
        printf("instruction inconnue, fin du programme\n");
        return 0;
        break;
    }
    int est_un_saut=(Code_Op >= 21 && Code_Op <= 27); //si on a eu un saut pas besoin de changer les registres d'etat
    if (!est_un_saut) {
        if (res_final == 0) processeur->Z = 1; 
        else processeur->Z = 0;
        if (res_final < 0) processeur->N = 1; 
        else processeur->N = 0;
        if (Code_Op >= 12 && Code_Op <= 17) processeur->C = 0; //on met le bit C à 0 pour les opérations qui ne génèrent jamais de retenue mais qui changent les registres d'etat
        if (Code_Op==28 || Code_Op==29) processeur->C=0;
    }
    if (Dest!=0){ //ON NE CHANGE JAMAIS r0!
        processeur->Registres[Dest]=res_final;
    }
    return 1;
}

int Execution_Programme(FILE *f){
    printf("Execution du fichier hexadecimal en cours...\n");
    if (!f){
        printf("fichier nul\n");
        return 0;
    }
    unsigned char Memoire[65536]; //notre mémoire fait 65536 octets char= 1 octet
    char **Lignes=Lire_Lignes_Fichier(f); //On charge chaque ligne du fichier
    if(!Lignes){
        printf("erreur d'allocation dans Lire_Lignes_Fichier ou fichier vide\n");
        fclose(f);
        return 0;
    }
    Cpu *processeur=malloc(sizeof(Cpu));
    if(!processeur){
        printf("erreur d'allocation processeur, arret execution\n");
        fclose(f);
        return 0;
    }
    Initialiser_Cpu(processeur);
    int i=0;
    while(Lignes[i]!=NULL){ // Chargement du code hexadécimal en mémoire 
        Stockage_Ligne_Memoire(Lignes[i], Memoire, &i);
    }
    unsigned int instruction; //instruction sur 32 bits
    unsigned int Code_Op; //5 bits non signés pour les différentes fonctions ex:"add"
    unsigned int Dest; // 5 bits non signé pour le numéro du registre
    unsigned int Src_1; // meme chose
    int Imm;
    int Src_2; //Src_2 peut être signé ou non en fonction de sa fonction
    int cpu_actif = 1;
    while(cpu_actif){
        if (processeur->PC < 0 || processeur->PC >= 65536) {
            printf("PC hors limites (%d)\n", processeur->PC);
            break;
        }
        //on charge la ligne du programme dans instruction
        instruction = (Memoire[processeur->PC] << 24) | (Memoire[processeur->PC+1] << 16) | (Memoire[processeur->PC+2] << 8) | (Memoire[processeur->PC+3]);
        processeur->PC += 4;
        Code_Op = (instruction >> 27) & 0x1F; //5 bits
        Dest = (instruction >> 22) & 0x1F;
        Src_1 = (instruction >> 17) & 0x1F;
        Imm = (instruction >> 16) & 0x1; // 1 bit
        Src_2 = instruction & 0xFFFF; // 16 bits
        cpu_actif = Executer_Instruction(processeur, Code_Op, Dest, Src_1, Imm, Src_2, Memoire); //on met à jour cpu_actif pour savoir quand le prog s'arrête
    }
    for (int j=0; Lignes[j]!=NULL; j++) free(Lignes[j]); //libère la mémoire étape par étape
    free(Lignes);
    fclose(f);
    free(processeur);
    return 0;
}