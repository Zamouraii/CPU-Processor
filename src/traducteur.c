#include "traducteur.h"


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>

#define NB_MAX 10
#define TAILLE_MAX 32
#define NB_REGISTRE 32
#define MAX_ETIQUETTE 100

int nbEtiquettes = 0;
struct etiquette tableEtiquettes[MAX_ETIQUETTE];

int puissance(int nombre, int exposant) {
    int resultat = 1;

    if (exposant < 0) {
        return 0; 
    }

    for (int i = 0; i < exposant; i++) {
        resultat *= nombre;
    }

    return resultat;
}


// PASSAGE BINAIRE À HEXADÉCIMAL




char *passageHexa(const char *binaire){
	char *hexadecimal=malloc(9);
	if (!hexadecimal) return NULL;
	
	for (int i=0; i<8; i++) {
        int bitHexa=0;

        for (int j=0; j<4; j++) {
            bitHexa= bitHexa + ((int)(binaire[i*4 + j]-'0'))*puissance(2,3-j);
        }
        if (bitHexa < 10){
        	hexadecimal[i]= '0'+ bitHexa;
        	}
        
		else {
		
		switch(bitHexa){ 
			case 10:
				hexadecimal[i]='A'; break;
			case 11:
				hexadecimal[i]='B'; break;
			case 12:
				hexadecimal[i]='C'; break;
			case 13:
				hexadecimal[i]='D'; break;
			case 14:
				hexadecimal[i]='E'; break;
			case 15:
				hexadecimal[i]='F'; break;
			}
			}
    }

    hexadecimal[8]='\0';
    return hexadecimal;
}

void fichierBintoHexa(const char *fbinaire, char *fhexa){
	FILE *binaire=fopen(fbinaire,"r");
	FILE *hexa = fopen(fhexa,"w");
	char ligneB[33];
	
	if (!binaire || !hexa) {
        perror("Erreur ouverture fichier");
        if (binaire) fclose(binaire);
    	if (hexa) fclose(hexa);
        return;
    }
        
    
    while(fgets(ligneB, 33, binaire)!=NULL){
		ligneB[strcspn(ligneB, "\t\n")] = '\0';	
		if (strlen(ligneB) != 32) continue;
		char *ligneH = passageHexa(ligneB);
		if (!ligneH) continue;  
		fprintf(hexa, "%s\n", ligneH);
    	free(ligneH);
    }
    fclose(binaire);
    fclose(hexa);
}
	
	
	
	
	
// FIN PASSAGE EN HEXA

// PASSAGE D'ASSEMBLEUR À BINAIRE




	// CONVERSION INSTRUCTION BINAIRE
	
char *conversionInstructionBin(char *instr){
	if (strcmp(instr, "or")  == 0) return "00000";
    if (strcmp(instr, "and") == 0) return "00001";
    if (strcmp(instr, "xor") == 0) return "00010";
    if (strcmp(instr, "add") == 0) return "00011";
    if (strcmp(instr, "sub") == 0) return "00100";
    if (strcmp(instr, "mul") == 0) return "00101";
    if (strcmp(instr, "div") == 0) return "00110";
    if (strcmp(instr, "shr") == 0) return "00111";
	if (strcmp(instr, "ldb") == 0) return "01100";
    if (strcmp(instr, "ldh") == 0) return "01101";
    if (strcmp(instr, "ldw") == 0) return "01110";
    if (strcmp(instr, "stb") == 0) return "01111";
    if (strcmp(instr, "sth") == 0) return "10000";
    if (strcmp(instr, "stw") == 0) return "10001";
    if (strcmp(instr, "jmp") == 0) return "10101";
    if (strcmp(instr, "jzs") == 0) return "10110";
    if (strcmp(instr, "jzc") == 0) return "10111";
    if (strcmp(instr, "jcs") == 0) return "11000";
    if (strcmp(instr, "jcc") == 0) return "11001";
    if (strcmp(instr, "jns") == 0) return "11010";
    if (strcmp(instr, "jnc") == 0) return "11011";
    if (strcmp(instr, "in")  == 0) return "11100";
    if (strcmp(instr, "out") == 0) return "11101";
    if (strcmp(instr, "rnd") == 0) return "11110";
    if (strcmp(instr, "hlt") == 0) return "11111";
	return NULL;
}



	// CONVERSION NUMERO DE REGISTRE EN BINAIRE
	
char *registreBin(unsigned int n) {
    if (n>31) return NULL;
    char *res = malloc(6);
    for (int i=4; i>=0; i--) {
    	if (n%2== 1){
        	res[i]='1';
    	} 
    
    	else {
        	res[i]='0';
        }
    n=n/2;
    }
    res[5]='\0';   
    return res;
}


	// AJOUT DES ZEROS AU BINAIRE POUR LE BON NOMBRE DE BIT
	
char *ajoutzeros(char *nb, int taillemax) {
    int longueur  = strlen(nb);

    if (longueur > taillemax) return NULL;
    char *fin = malloc(taillemax + 1);
    if (!fin) return NULL;
    
    int nbZeros = taillemax-longueur;
    for(int i = 0; i<nbZeros; i++) {
        fin[i]='0';
    }
    for(int j = 0; j<longueur; j++){
        fin[j+nbZeros]=nb[j];
    }
    fin[taillemax]='\0';
    return fin;
}


	// CONVERSION COMPLETE DE DEST ET SOURCE 1 EN BINAIRE
	
char *transfoNumSourc1(char *s){
	if (!s||strlen(s)<2) return NULL;
    char *t=s+1;
    int x=atoi(t);
    char *n=registreBin(x);
    if (!n) return NULL;
    char *res=ajoutzeros(n,5);
    free(n);
    return res;
}

   //CONVERSION D'UN INT EN STRING BINAIRE
char *IntStringBinaire(int valeur) {
    char *binaire=malloc(17); 
    if (!binaire) return NULL;
    for (int i = 15; i >= 0; i--) {
        if ((valeur >> i) & 1) {
            binaire[15 - i] = '1';
        } else {
            binaire[15 - i] = '0';
        }
    }
    binaire[16] = '\0';
    return binaire;
}


	// CONVERSION VAL IMM EN BINAIRE (PRENDS DES VAL NEG)

char *transfoValImm(char *s){
    if (s[1]=='h'){
        unsigned int valeur;
        sscanf(s+2, "%x", &valeur);
        return IntStringBinaire(valeur);
    }
    int x = atoi(s+1);
    if (x>32767 || x<-32768) return NULL;

    char *binaire = malloc(17);
    if (!binaire) return NULL;

    unsigned int ux = (x<0)?(65536 + x):x;
    for (int i=15;i>=0;i--){
        binaire[i] = (ux%2)?'1':'0';
        ux= ux/2;
    }
    binaire[16]='\0';
    return binaire;
}


	// TRANSFORMATION REGISTRE SOURCE 2 EN BINAIRE (16 BIT)

char *transfoNumSourc2(char *s){
	if (!s || strlen(s) < 2) return NULL;
    char *t=s+1;
	int x=atoi(t);
    char *n=registreBin(x);
    if (!n) return NULL;
    char *res=ajoutzeros(n,16);
    free(n);
    return res;
}



	// DEPARTAGEMENT DE CHAQUE ARGUMENT D'UNE LIGNE

int creationToken(char *ligne, char tabToken[NB_MAX][TAILLE_MAX]) {
    int cpt = 0;
    int i = 0;
    int j = 0;

    while (ligne[i] != '\0' && cpt < NB_MAX) {
        if (ligne[i] == ';') break; 
        while (ligne[i] == ' ' || ligne[i] == '\t' || ligne[i] == ',' || ligne[i] == '\n' || ligne[i] == '\r') {
            i++;
        }
        if (ligne[i] == '\0' || ligne[i] == ';') break;
        j = 0;
        while (ligne[i] != '\0' &&
               ligne[i] != ' ' && 
               ligne[i] != '\t' && 
               ligne[i] != ',' && 
               ligne[i] != '\n' && 
               ligne[i] != '\r' &&
               ligne[i] != ';' &&
               j < TAILLE_MAX) {
            
            tabToken[cpt][j] = ligne[i];
            i++;
            j++;
        }
        tabToken[cpt][j] = '\0';
        cpt++;
    }
    return cpt;
}



	// DECISION DE LA VALEUR PRISE PAR LE BIT IMM

char *detectionImmReg(char *s){
	if (s[0]=='#')return "1";
	else if (s[0]=='R' || s[0]=='r' || s[0]=='(' ) return "0";
	return NULL;
}



	// CAS PARTICULIER LD* ET ST*	

void formatLDST(char *s, char *parenthese, char *S){
	int i=1, j=0, z=0;
	while(s[i]!=')' && s[i]!='\0') {
		parenthese[j]=s[i];
		j++;
		i++;
	}
	parenthese[j] = '\0';
	if (s[i]==')') i++;
	while(s[i]!='\0'){
		S[z]=s[i];
		z++;
		i++;
	}
	S[z]='\0';
}


	// ASSEMBLE TOUTES LES DIFFERENTES PARTIES DE L'INSTRUCTION ASSEMBLEUR

char *concatenation32bit(char *operation, char *rd, char *rn, char *imm, char *src2) {
    char *instr = malloc(33);
    if (!instr) return NULL;
    int i = 0;

    for (int j=0; j<5; j++) {
    	instr[i]=operation[j];
    	i++;}
    
    for (int j=0; j<5; j++) {
    	instr[i]= rd[j];
    	i++;}
    
    for (int j=0; j<5; j++) {
    	instr[i]= rn[j];
    	i++;}
    
    instr[i]=imm[0];
    i++;
    
    for (int j=0; j<16; j++) {
    	instr[i++]=src2[j];}

    instr[32]= '\0';
    return instr;
}




//PARTIE ETIQUETTE :



	// DETECTION D'ETIQUETTE

	int detectionEtiquette(char *token) {
    	int longueur=strlen(token);
    	if (longueur>0 && token[longueur-1]==':')
        	return 1;
    	return 0;
	}


	//AJOUT D'UNE ETIQUETTE A LA LISTE DES ETIQUETTES
	
	
	void ajouterEtiquette(const char *nom, int adresse) {
    	if (nbEtiquettes >= MAX_ETIQUETTE) return;

    	strncpy(tableEtiquettes[nbEtiquettes].nom, nom, 19);
    	tableEtiquettes[nbEtiquettes].nom[19] = '\0';
    	tableEtiquettes[nbEtiquettes].adresse = adresse;
    	nbEtiquettes++;
	}


	// RETROUVER UNE ETIQUETTE A PARTIR DE SON NOM DANS LE TABLEAU
	
	
	int trouverEtiquette(const char *nom) {
    for (int i = 0; i < nbEtiquettes; i++) {
        if (strcmp(tableEtiquettes[i].nom, nom) == 0)
            return tableEtiquettes[i].adresse;
    }
    return -1;
}



	// PREMIER PASSAGE POUR DETECTER LES ETIQUETTES


void recupEtiquette(char *fassembleur) {
    FILE *f = fopen(fassembleur, "r");
    if (!f) return;
    char ligne[64];
    int adresse = 0;
	while (fgets(ligne, sizeof(ligne), f)) {
		char tokens[NB_MAX][TAILLE_MAX];
		int nb = creationToken(ligne, tokens);
		if (nb == 0) continue;
		int est_etiquette=detectionEtiquette(tokens[0]);
		if (est_etiquette) {
			tokens[0][strlen(tokens[0]) - 1] = '\0'; // Enlève ':'
			ajouterEtiquette(tokens[0], adresse);
		}
		if (!est_etiquette || nb > 1) {
        adresse = adresse + 4;
		}
	}
    fclose(f);
}

//FIN PARTIE ETIQUETTE



	// GESTION DES DIFFERENTS FORMATS DE FONCTIONS



char *assemblerLigne(char *ligne) {
    char tokens[NB_MAX][TAILLE_MAX];
    int nbTokens=creationToken(ligne, tokens);
    if (nbTokens == 0) return NULL;
    int indice=0;
    
	if (detectionEtiquette(tokens[0])) {
        indice = 1;
    }
    
    if (nbTokens>=2 && detectionEtiquette(tokens[1])==1) return NULL;
    
    if (nbTokens <= indice) return NULL;
    
    char *operation= conversionInstructionBin(tokens[indice]);
    if (!operation) return NULL;
    
    char *rd= "00000";
    char *rn= "00000";
    char *imm= "0";
    char *src2= "0000000000000000";
    
    char *instruction=NULL;

    if (strcmp(tokens[indice], "hlt") == 0) {
    	if (nbTokens != indice+1) return NULL;
		instruction = concatenation32bit(operation, rd, rn, imm, src2);
    	return instruction;
    }

    if (strcmp(tokens[indice], "in") == 0 || strcmp(tokens[indice], "out") == 0) {
        if (nbTokens <= indice+1) return NULL;
        rd = transfoNumSourc1(tokens[indice + 1]);
        if (!rd) return NULL;
        instruction = concatenation32bit(operation, rd, rn, imm, src2);
        free(rd);
        return instruction;
    }

    if (strcmp(tokens[indice], "jmp") == 0 ||
        strcmp(tokens[indice], "jzs") == 0 ||
        strcmp(tokens[indice], "jzc") == 0 ||
        strcmp(tokens[indice], "jcs") == 0 ||
        strcmp(tokens[indice], "jcc") == 0 ||
        strcmp(tokens[indice], "jns") == 0 ||
        strcmp(tokens[indice], "jnc") == 0) {
        
		if (nbTokens != indice+2) return NULL;
		
		int adr = trouverEtiquette(tokens[indice + 1]);

		if (adr >= 0) {
    		imm = "1";
    		char tmp[50];
    		sprintf(tmp, "#%d", adr);
    		
    		char *val = transfoValImm(tmp);
    		if (!val) return NULL;
    		src2 = ajoutzeros(val, 16);
    		free(val);
			} 
		else {
    		imm = detectionImmReg(tokens[indice + 1]);
   			if (imm[0] == '1'){
   				char *val = transfoValImm(tokens[indice + 1]);
   				if (!val) return NULL;
       			src2 = ajoutzeros(val, 16);
       			free(val);}
    		else{
        		src2 = transfoNumSourc2(tokens[indice + 1]);}
			}

        instruction = concatenation32bit(operation, rd, rn, imm, src2);
        free(src2);
    	return instruction;
    }
    
    if (strcmp(tokens[indice], "ldb") == 0 ||
        strcmp(tokens[indice], "ldh") == 0 ||
        strcmp(tokens[indice], "ldw") == 0 ){
        	if (nbTokens != indice+3) return NULL;
			char *parenthese=malloc(10);
        	char *S=malloc(10);
        	

			rd= transfoNumSourc1(tokens[indice+1]);
    		formatLDST(tokens[indice+2], parenthese, S);
    		rn= transfoNumSourc1(parenthese);
    		
			imm = detectionImmReg(S);
			if (imm[0]=='1') {
				char *val = transfoValImm(S);
    			if (!val) return NULL;
    			src2 = ajoutzeros(val, 16);
    			free(val);
				//src2 = ajoutzeros(transfoValImm(S), 16);
				}
			else 
				src2=transfoNumSourc2(S);
			
        	instruction = concatenation32bit(operation, rd, rn, imm, src2);
        	
        	free(rd);
    		free(rn);
    		free(src2);
    		free(parenthese);
			free(S);
    		return instruction;
        }
        
    if (strcmp(tokens[indice], "stb") == 0 ||
        strcmp(tokens[indice], "sth") == 0 ||
        strcmp(tokens[indice], "stw") == 0 ){
        	char *parenthese= malloc(10);
        	char *S= malloc(10);
        	
        	if (nbTokens != indice+3) return NULL;
        	formatLDST(tokens[indice+1], parenthese, S);
        	rd=transfoNumSourc1(parenthese);
        	rn=transfoNumSourc1(tokens[indice + 2]);
        	
        	imm=detectionImmReg(S);
        	if(imm[0]=='1'){ 
        		char *val = transfoValImm(S);
    			if (!val) return NULL;
    			src2 = ajoutzeros(val,16);
    			free(val);
        		
        		}
        	else src2=transfoNumSourc2(S);
        	
        	instruction = concatenation32bit(operation, rd, rn, imm, src2);
        	free(rd);
    		free(rn);
    		free(src2);
    		free(parenthese);
    		free(S);
    		return instruction;
        }  
    
    
    if (strcmp(tokens[indice], "add") == 0 ||
        strcmp(tokens[indice], "and") == 0 ||
        strcmp(tokens[indice], "or") == 0 ||
        strcmp(tokens[indice], "xor") == 0 ||
        strcmp(tokens[indice], "sub") == 0 ||
        strcmp(tokens[indice], "mul") == 0 ||
        strcmp(tokens[indice], "div") == 0 ||
        strcmp(tokens[indice], "rnd") == 0 ||
        strcmp(tokens[indice], "shr") == 0) {
        
			if (nbTokens != indice+4) return NULL;
			
    		rd = transfoNumSourc1(tokens[indice + 1]);
   		 	rn = transfoNumSourc1(tokens[indice +2]);
    		imm = detectionImmReg(tokens[indice + 3]);

    		if (imm[0] == '1'){
    			char *val = transfoValImm(tokens[indice + 3]);
    			if (!val) return NULL;
    			src2 = ajoutzeros(val, 16);
    			free(val);
        		}
    		else
        		src2 = transfoNumSourc2(tokens[indice + 3]); 

    		instruction = concatenation32bit(operation, rd, rn, imm, src2);
    		free(rd);
    		free(rn);
    		free(src2);
    		return instruction;
		}
	return NULL;
	}
		


int fichierAsmVersBin(char *fassembleur, char *fbin) {
    FILE *f=fopen(fassembleur, "r");
    FILE *p=fopen(fbin, "w");


    if (!f || !p) {
        perror("Erreur ouverture fichier");
        if(f) fclose(f); 
        if(p) fclose(p);
        return 0;
    }
	char ligne[256];
    while (fgets(ligne, sizeof(ligne), f)){
    
    	int len = strlen(ligne);
		if (len > 0 && (ligne[len-1] == '\n' || ligne[len-1] == '\r')) {
    	ligne[len-1] = '\0';
    	}
    	
    	char tokens[NB_MAX][TAILLE_MAX];
        int nbArg = creationToken(ligne, tokens);
        if (nbArg == 0) continue;
        if (nbArg == 1 && detectionEtiquette(tokens[0])) continue;

        char *instrBin= assemblerLigne(ligne);
        if (!instrBin) continue;
        fprintf(p, "%s\n", instrBin);
        free(instrBin);
    }

    fclose(f);
    fclose(p);
	return 1;
}


int Traduction(char *nom_fichier) {
	printf("Traduction en cours...\n");
   	recupEtiquette(nom_fichier);
    if(!fichierAsmVersBin(nom_fichier, "binaire.txt")) return 0;
    fichierBintoHexa("binaire.txt", "hexa.txt");
    return 1;
}






