#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "text.h"

int tests_reussis = 0;
int tests_total = 0;

void verifier(int resultat, char *nom) {

    tests_total++;

    if (resultat) {
        printf("OK %s\n", nom);
        tests_reussis++;
    } else {
        printf("ECHEC %s\n", nom);
    }
}

int main(int argc,char*argv[]) {

    if(argc !=2) {
        printf("Usage : %s texte.txt\n",argv[0]);
        return 1;
    }

    printf(".......TESTS ......\n\n");

    // Creation de la table de hachage
    HashTable *tab = hash_create(10);

    verifier(tab != NULL, "Creation de la table de hachage");

    if (tab == NULL) {
        return 1;
    }

    

    //  Chargement du fichier
    char *texte = texte_charger(argv[1]);

    verifier(texte != NULL, "Chargement du fichier");


    if (texte != NULL) {

      
        //  Decoupage
        s_tokens *tokens = texte_decoup(texte, tab);

        verifier(tokens != NULL, "Decoupage du texte");

        if (tokens != NULL) {

            verifier(tokens->nb == 83,
                     "Nombre de jetons");

            verifier(tokens->jetons[0]->type == WORD,
                     "Premier jeton WORD");

            verifier(tokens->jetons[1]->type == SHORT_SPACE,
                     "Deuxieme jeton SHORT_SPACE");
            verifier(tokens->jetons[3]->type == SPACE,
                     "Troisième jeton SPACE");
            verifier(tokens->jetons[0]->textOffset == 0,
                     "Offset du premier jeton");

            verifier(tokens->jetons[1]->textOffset == 2,
                     "Offset du deuxieme jeton");
        }

        free(texte);
    }

    // Resultat final
    printf("\n......BILAN DES TESTS ......\n");
    printf("%d / %d tests reussis\n", tests_reussis, tests_total);

    
    hash_destroy(tab);

    if(tests_reussis == tests_total) {
        return 0;
    } 
    return 1;

}