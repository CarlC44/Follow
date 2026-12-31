/* 
   Usage : ./jalon4 reference.txt nouveau.txt
   Affiche la longueur de la PLSC puis le texte aligné :
     mot        mot commun
     [-mot-]    mot supprimé (ERASE)
     [+mot+]    mot inséré (INSERT)
     [~mot~]    mot remplacé (REPLACE, nouveau mot affiché) */

#include <stdio.h>
#include <stdlib.h>
#include "align.h"

static void afficher(s_tokens *tokens) {
    int i;
    for (i = 0; i < tokens->nb; i++) {
        struct token *jeton = tokens->jetons[i];
        switch (jeton->type) {
        case WORD:
            printf("%s", jeton->data.word);
            break;
        case ERASE:
            printf("[-%s-]", jeton->data.word);
            break;
        case INSERT:
            printf("[+%s+]", jeton->data.word);
            break;
        case REPLACE:
            printf("[~%s~]", jeton->data.word);
            break;
        case SHORT_SPACE:
            printf("%s", jeton->data.space);
            break;
        case SPACE:
            printf("%s", jeton->data.word);
            break;
        default:
            break;
        }
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    HashTable *tab;
    char *texte_ref;
    char *texte_nouv;
    s_tokens *reference;
    s_tokens *nouveau;
    s_tokens *aligne;

    if (argc != 3) {
        printf("Usage : %s reference.txt nouveau.txt\n", argv[0]);
        return 1;
    }

    tab = hash_create(100);
    if (tab == NULL) {
        return 1;
    }

    texte_ref = texte_charger(argv[1]);
    texte_nouv = texte_charger(argv[2]);
    if (texte_ref == NULL || texte_nouv == NULL) {
        printf("Impossible de charger un des fichiers\n");
        free(texte_ref);
        free(texte_nouv);
        hash_destroy(tab);
        return 1;
    }

    /* Même table de hachage pour les deux textes : un mot commun
       pointe alors sur le même exemplaire unique. */
    reference = texte_decoup(texte_ref, tab);
    nouveau = texte_decoup(texte_nouv, tab);
    if (reference == NULL || nouveau == NULL) {
        printf("Echec du decoupage\n");
        free(texte_ref);
        free(texte_nouv);
        hash_destroy(tab);
        return 1;
    }

    printf("Longueur de la PLSC : %d\n", plsc_longueur(reference, nouveau));

    aligne = texte_aligner(reference, nouveau);
    if (aligne == NULL) {
        printf("Echec de l'alignement\n");
        return 1;
    }
    afficher(aligne);

    tokens_liberer(aligne);
    tokens_liberer(reference);
    tokens_liberer(nouveau);
    free(texte_ref);
    free(texte_nouv);
    hash_destroy(tab);
    return 0;
}
