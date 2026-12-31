/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe
Développeur 2 : Anthony Kanaan

Jalon 3 : tests du découpage du fichier passé en argument

------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "text.h"

static int tests_reussis = 0;
static int tests_total = 0;

static void verifier(int resultat, const char *nom) {
    tests_total++;
    if (resultat) {
        printf("OK    %s\n", nom);
        tests_reussis++;
    } else {
        printf("ECHEC %s\n", nom);
    }
}

// On utilise les mêmes délimiteurs que dans text.c
static int est_delimiteur(char c) {
    return c == ' ' || c == '\t' || c == '\n';
}

// On compte un groupe au début et à chaque passage mot/espace ou espace/mot.
static int compter_groupes(char *texte) {
    int nb = 0;

    for (int i = 0; texte[i] != '\0'; i++) {
        if (i == 0 || est_delimiteur(texte[i]) != est_delimiteur(texte[i - 1])) {
            nb++;
        }
    }
    return nb;
}

static char *chaine_jeton(struct token *jeton) {
    if (jeton == NULL) {
        return NULL;
    }
    if (jeton->type == WORD || jeton->type == SPACE) {
        return jeton->data.word;
    }
    if (jeton->type == SHORT_SPACE) {
        // On vérifie que la chaîne se termine bien dans les 4 cases.
        for (int i = 0; i < 4; i++) {
            if (jeton->data.space[i] == '\0') {
                return jeton->data.space;
            }
        }
    }
    return NULL;
}

static int type_correct(struct token *jeton, char *chaine, size_t longueur) {
    if (longueur == 0) {
        return 0;
    }
    if (jeton->type == SHORT_SPACE && longueur > 3) {
        return 0;
    }
    if (jeton->type == SPACE && longueur < 4) {
        return 0;
    }

    for (size_t i = 0; i < longueur; i++) {
        if (jeton->type == WORD && est_delimiteur(chaine[i])) {
            return 0;
        }
        if (jeton->type != WORD && !est_delimiteur(chaine[i])) {
            return 0;
        }
    }
    return 1;
}

// Les chaînes restent dans la table de hachage.
static void liberer_tokens(s_tokens *t) {
    for (int i = 0; i < t->nb; i++) {
        free(t->jetons[i]);
    }
    free(t->jetons);
    free(t);
}

static void tester_decoupage(char *texte, HashTable *tab, const char *nom) {
    printf("\n--- %s ---\n", nom);
    s_tokens *t = texte_decoup(texte, tab);
    verifier(t != NULL, "Decoupage");
    if (t == NULL) {
        return;
    }

    verifier(t->nb == compter_groupes(texte), "Nombre de jetons");

    int reconstruction = 1;
    int positions = 1;
    int types = 1;
    int alternance = 1;
    int uniques = 1;
    size_t position = 0;
    size_t taille = strlen(texte);

    for (int i = 0; i < t->nb; i++) {
        struct token *jeton = t->jetons[i];
        char *chaine = chaine_jeton(jeton);
        if (chaine == NULL) {
            verifier(0, "Jeton invalide");
            printf("Indice du jeton : %d\n", i);
            liberer_tokens(t);
            return;
        }

        // On vérifie la position et le contenu avant de passer au jeton suivant.
        size_t longueur = strlen(chaine);
        if (jeton->textOffset < 0 || (size_t)jeton->textOffset != position) {
            positions = 0;
        }
        if (reconstruction && strncmp(texte + position, chaine, longueur) != 0) {
            reconstruction = 0;
        }
        position += longueur;

        if (!type_correct(jeton, chaine, longueur)) {
            types = 0;
        }

        // Deux mots ou deux groupes d'espaces ne doivent pas se suivre.
        if (i > 0) {
            int avant = t->jetons[i - 1]->type == WORD;
            int actuel = jeton->type == WORD;
            if (avant == actuel) {
                alternance = 0;
            }
        }

        // On compare les adresses pour vérifier que le mot est partagé.
        if (jeton->type == WORD && hash_get(tab, chaine) != chaine) {
            uniques = 0;
        }
    }

    verifier(reconstruction && position == taille, "Reconstruction du texte");
    verifier(positions && position == taille, "Positions des jetons");
    verifier(types, "Types des jetons");
    verifier(alternance, "Alternance mot/espace");
    verifier(uniques, "Mots uniques dans la table");
    liberer_tokens(t);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage : %s texte.txt\n", argv[0]);
        return 1;
    }

    printf("....... TESTS DU JALON 3 .......\n");
    HashTable *tab = hash_create(10);
    verifier(tab != NULL, "Creation de la table de hachage");
    if (tab == NULL) {
        return 1;
    }

    char *texte = texte_charger(argv[1]);
    verifier(texte != NULL, "Chargement du fichier");
    if (texte != NULL) {
        tester_decoupage(texte, tab, argv[1]);
        free(texte);
    }

    hash_destroy(tab);

    printf("\n....... BILAN DES TESTS .......\n");
    printf("%d / %d tests reussis\n", tests_reussis, tests_total);
    if (tests_reussis == tests_total) {
        return 0;
    }
    return 1;
}
