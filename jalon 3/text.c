/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan


Date de Modification : 12/11/2026

Dernière Modification : 19/11/2026
//----------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "text.h"


char * texte_charger(char * nom_fichier) {
    FILE * f=fopen(nom_fichier,"rb");
    if(f == NULL) {
        return NULL;
    }

    // taille du fichier : on va à la fin et on regarde la position
    if(fseek(f,0,SEEK_END) != 0) {
        fclose(f);
        return NULL;
    }
    long n=ftell(f);
    if(n < 0) {
        fclose(f);
        return NULL;
    }
    rewind(f);

    char * texte=(char*) malloc(n+1);   // +1 pour le '\0'
    if(texte == NULL) {
        exit(1);
    }

    long lu=(long) fread(texte,1,n,f); //pour lire 1 est la taille est char est on met le contenu dans texte
    fclose(f);
    if(lu != n) {
        free(texte);
        return NULL;
    }
    texte[n]='\0';

   
    return texte;
}


/* espace, tabulation ou retour à la ligne */
static int est_delimiteur(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

/*pour ajouter des tokens dans un tableau */
static void add_tokens(s_tokens *t,struct token*jeton) {
    if(t->nb==t->capacite){
        int nouv;
        if(t->capacite==0){
            nouv=16;
        }else{
            nouv=2*t->capacite; // on double 
        }

        struct token ** tmp= realloc(t->jetons,nouv*sizeof(*tmp));
        if(tmp==NULL){
            exit(1);
        }
        t->jetons=tmp;
        t->capacite=nouv;
    }

    t->jetons[t->nb]=jeton;
    t->nb++;
}

/* range dans la table de hashage les longueur caractères à partir de debut
   et renvoie l'exemplaire unique de la chaîne */
static char * texte_ranger(HashTable * tab, char * debut, int longueur) {
    char*tmp=(char*) malloc(longueur+1); // +1 pour le '\0'
    if(tmp==NULL){
        return NULL;
    }
    memcpy(tmp,debut,longueur);
    tmp[longueur]='\0';

    char*unique=hash_get(tab,tmp);

    free(tmp);

    return unique;
    
}

s_tokens *texte_decoup(char*texte,HashTable *tab){
    s_tokens * t=(s_tokens*)malloc (sizeof(s_tokens)); // tableau de jetons
    if(t==NULL){
        return NULL;
    }
    t->jetons=NULL;
    t->nb=0;
    t->capacite=0;

    int i=0;

    while(texte[i]!='\0') {
        struct token *jeton=(struct token *) malloc(sizeof(struct token));

        if(jeton==NULL) {
            return NULL;
        }

        jeton->textOffset=i; // au debut

        int debut =i;

        int delim=est_delimiteur(texte[i]);

        while(texte[i]!='\0' && est_delimiteur(texte[i])== delim) { // on avance jusqu'à la fin du groupe
            i++;
        }

        int longueur=i-debut;
           // on remppli le jeton selon son type
        if(!delim) {
            jeton->type=WORD;
            jeton->data.word=texte_ranger(tab,&texte[debut],longueur);
        }else if(longueur <= 3) { /* space[4] : 3 caracteres + '\0' */
            jeton->type=SHORT_SPACE;
            for(int j=0;j<4;j++){
                jeton->data.space[j]= '\0';
            }
            for(int j=0;j<longueur;j++){
                jeton->data.space[j]= texte[debut+j];
            }
        } else{
            jeton->type=SPACE;
            jeton->data.word=texte_ranger(tab,&texte[debut],longueur);
        }

        add_tokens(t,jeton); // on range le jeton dans le tableau t

    }
    return t;
}

