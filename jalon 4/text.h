/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan


Date de Modification : 12/11/2026

Dernière Modification : 19/11/2026

*/
/*----------------------------------------------------------*/
#include "strhash.h"

struct token {
        enum { WORD, SHORT_SPACE, SPACE, ERASE,
        INSERT , REPLACE, EMPTY } type ;
        int textOffset;
        union {
            char * word ;
            char space[4];
        } data;
};

typedef struct {
   struct token **jetons; // tableau de pointeurs sur les jetons
    int nb;    // nombre de jetons
    int capacite; // nombre de cases du allouées dans le tableau
}s_tokens;

char * texte_charger(char * nom_fichier) ;
s_tokens *texte_decoup(char*texte,HashTable *tab);