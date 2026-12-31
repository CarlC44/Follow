/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan


Date de Modification : 12/11/2026

Dernière Modification : 19/11/2026

*/
/*----------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "strhash.h"


HashTable * hash_create(int size) {
    if(size < 0) return NULL;

    HashTable * tab=(HashTable *)malloc(sizeof(HashTable));
    
    if(tab == NULL) {
        return NULL;
    }
    tab->taille=size;
    tab->tab=(s_node**)malloc(size*sizeof(s_node*));
    if(tab->tab == NULL) {
         return NULL;
    }
    for(int i=0;i<tab->taille;i++) {
        tab->tab[i]=list_create();
    }

    return tab;
}

void affiche_hash(HashTable *tab) {
    printf("\n");
    for(int i=0; i<tab->taille; i++) {
        printf("entrée %d: ", i);
        affiche(tab->tab[i]);
        printf("\n");
    }
}

void hash_destroy(HashTable *tab) {
    for(int i=0;i<tab->taille;i++){
        list_destroy(tab->tab[i]); //vider les entrées
    }
    free(tab->tab); //liberer du tableau de pointeurs 
    free(tab); // liberer la structure 
}

void hash_liberer(HashTable * tab) { // vider les entrées
    for(int i=0;i<tab->taille;i++) {
        list_destroy(tab->tab[i]);
    
    }
}

static int hash_function(HashTable*tab,char*mot){
    unsigned int key=0; 

   int i=0;
   while(mot[i]!='\0') {
    key=key*2 + (unsigned char)(mot[i]); // unsigned char pour rattraper les caractères spéciaux
    i++;
   }
   
   return key%(unsigned int)tab->taille;
}

static int compare_str(s_node *node,void *data) { // fonction avec des char
	int r =strcmp((char*)list_get_data(node),(char*)data);

	if (r<0) { return -1; } // node < data

	else if (r>0) {return 1;} // node > data

	else {return 0;} // node == data
	
}

s_node * hash_insert(HashTable*tab,char*mot) {
    s_node * insere;
 
    int key=hash_function(tab,mot);
    insere=list_orderedAppend(&(tab->tab[key]),compare_str,mot);

    return insere;
}

HashTable *hash_delete(HashTable*tab,char* mot) {
    int key=hash_function(tab,mot);

    s_node * node=tab->tab[key]; // chaine contenant le mot
    // parcourt de la chaine
    while(node !=NULL && strcmp((char*)list_get_data(node),mot)!=0) { // on compare pour trouver le mot avec strcmp
        node=list_next(node);
    }

    if(node !=NULL) {
        tab->tab[key]=list_remove(tab->tab[key],list_get_data(node));
    }

    return tab;
}

static int compter(s_node*node){
    int n=0;
    while(node !=NULL){
        n++;
        node=node->next;
    }

    return n;
}

void hash_stats(HashTable*tab){
    if(tab==NULL || tab->taille < 0 || tab->tab == NULL) {
        printf("LA TABLE EST VIDE");
    }

    int total =0;
    int max=0;
    int min=0;

    for(int i=0;i<tab->taille;i++) {
        int n= compter(tab->tab[i]);

        total+=n;
        if(i == 0 ||n > max) {
            max= n;
        }
        if(i ==0 ||n < min) {
            min=n;
        }
    }

    double moyenne= (double) total / tab->taille;

    double sum_Carré=0.0;

    for(int i=0;i<tab->taille;i++){
        double s= compter(tab->tab[i])-moyenne ;// (n-Moyenne)

        sum_Carré+=s*s; // (s-Moyenne)*(s-Moyenne)
    }

    double ecart_type=sqrt(sum_Carré/tab->taille); // √(((s-Moyenne)*(s-Moyenne))/taille)

    printf("L'écart type est de : %f \n",ecart_type);
    printf("Le total est de : %d \n",total);
    printf("Le max est de : %d \n",max);
    printf("Le minimum est de : %d \n",min);
}

// cherche le noeud contenant mot dans l'entrée key (comparaison du texte)
static s_node * hash_chercher(HashTable*tab,int key,char*mot) {
    s_node * current=tab->tab[key];

    while(current != NULL && compare_str(current,mot) == -1) { // la liste est triée
        current=list_next(current);
    }
    if(current != NULL && compare_str(current,mot) == 0) {
        return current;
    }
    return NULL;
}

// renvoie l'exemplaire unique de mot rangé dans la table
// si mot est absent, une copie est insérée
char * hash_get(HashTable*tab,char*mot) {
    int key=hash_function(tab,mot);

    s_node * trouve=hash_chercher(tab,key,mot);
    if(trouve != NULL) {
        return (char*) list_get_data(trouve);
    }

    char * copie=(char*) malloc(strlen(mot)+1);
    if(copie == NULL) {
        exit(1);
    }
    strcpy(copie,mot);

    list_orderedAppend(&(tab->tab[key]),compare_str,copie);
    return copie;
}