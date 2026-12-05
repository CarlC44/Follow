
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "strhash.h"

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

int main(void) {

    printf(".......TESTS AUTOMATISES DU MODULE STRHASH ......\n\n");

    // Creation de la table
    HashTable *tab = hash_create(10);

    verifier(tab != NULL, "Creation de la table");

    if (tab != NULL) {

        // Creation des mots
        char mot1[] = "pomme";
        char mot2[] = "banane";
        char mot3[] = "orange";
        char mot4[] = "fraise";

        // Insertion des mots
        s_node *n1 = hash_insert(tab, mot1);
        verifier(n1 != NULL, "Insertion de pomme");

        s_node *n2 = hash_insert(tab, mot2);
        verifier(n2 != NULL, "Insertion de banane");

        s_node *n3 = hash_insert(tab, mot3);
        verifier(n3 != NULL, "Insertion de orange");

        s_node *n4 = hash_insert(tab, mot4);
        verifier(n4 != NULL, "Insertion de fraise");

       

        // Suppression d'un mot
        tab = hash_delete(tab, mot2);

        verifier(tab != NULL, "Suppression de banane");


        // Statistiques
        printf("\n--- STATISTIQUES ---\n");
        hash_stats(tab);

        // Liberation de la table
        hash_destroy(tab);

        printf("\nTable detruite.\n");
    }

    // Bilan des tests
    printf("\n......BILAN DES TESTS ......\n");
    printf("%d / %d tests reussis\n",
           tests_reussis, tests_total);

    if (tests_reussis == tests_total) {
        return 0;
    }

    return 1;
}
