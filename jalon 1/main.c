#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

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

    printf(".......TESTS......\n\n");

    // Creation des donnees
    int a = 10;
    int b = 20;
    int c = 30;
    int d =60;
    int e = 5;

    s_node * insere;
    s_node * insere2;

    // Creation de la liste
    s_node *head = NULL;

    head = list_insert(head, &a);

    verifier(head != NULL, "Creation de la liste");

    if (head != NULL) {

        // Recuperation de la donnee
        verifier(list_get_data(head) == &a,"Recuperation de la donnee");

        // Modification de la donnee
        list_set_data(head, &b);

        verifier(list_get_data(head) == &b, "Modification de la donnee");

        // Insertion en tete
        head = list_insert(head, &a);

        verifier(list_get_data(head) == &a,"Insertion en tete");

        // Ajout en fin
        head = list_append(head, &c);

        verifier(head->next != NULL && list_get_data(head->next) == &b,"Verification du deuxieme element");

        verifier(head->next->next != NULL && list_get_data(head->next->next) == &c, "Ajout en fin de liste");

        // Verification du noeud suivant
        verifier(list_next(head) == head->next, "Passage au noeud suivant");

        // Suppression d'un element
        head = list_remove(head, &b);

        verifier(head != NULL && head->next != NULL && list_get_data(head->next) == &c && head->next->next == NULL, "Suppression d'un element");

        // Suppression de la tete
        head = list_headRemove(head);

        verifier(head != NULL && list_get_data(head) == &c, "Suppression de la tete");
        
        // verification du order append 
       insere = list_orderedAppend(&head, compare,&d);
        verifier(insere != NULL, "insertion de une donner en ordre ( a la fin)");
        
         insere2 = list_orderedAppend(&head, compare,&e);
        verifier(insere2 != NULL, "insertion de une donner en ordre ( au debut)");
        s_node * insere3;
        int f = 40;
        int g=40;
        s_node * insere4;

        insere3 = list_orderedAppend(&head, compare,&f);
        verifier(insere3 != NULL, "insertion de une donner en ordre ( au milieu)");


        insere4 = list_orderedAppend(&head, compare,&g);
        verifier(insere4 == NULL, " echec de l'insertion de une donner en ordre en doublon");
        // Destruction de la liste
        list_destroy(head);
        
        printf("\nListe detruite.\n");
    }

    // Resultat final
    printf("\n......BILAN DES TESTS ......\n");
    printf("%d / %d tests reussis\n",
           tests_reussis, tests_total);

    if (tests_reussis == tests_total) {
        return 0;
    }

    return 1;
}
