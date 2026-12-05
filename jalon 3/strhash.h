/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan


Date de Modification : 12/11/2026

Dernière Modification : 19/11/2026

*/
/*----------------------------------------------------------*/

#include "list.h"



typedef struct {
    int taille;
    s_node ** tab;
} HashTable;


HashTable * hash_create(int size) ;
void hash_destroy(HashTable *tab);
void hash_liberer(HashTable * tab);
s_node * hash_insert(HashTable*tab,char*mot);
HashTable *hash_delete(HashTable*tab,char* mot);
void hash_stats(HashTable*tab);
void affiche_hash(HashTable * tab);
char * hash_get(HashTable*tab,char*mot);