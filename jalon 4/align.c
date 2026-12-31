/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan



*/
/*----------------------------------------------------------*/

#include <stdlib.h>
#include <string.h>
#include "align.h"
#include <stdint.h>
#include <limits.h>

/* Le main utilise la même table de hachage pour les deux textes. */
static int mots_egaux(struct token *a, struct token *b) {
    if (a->data.word == NULL || b->data.word == NULL) {
        return 0;
    }
    if (a->data.word == b->data.word) {
        return 1;
    }
    return strcmp(a->data.word, b->data.word) == 0;
}

/* On double la capacité du tableau lorsqu'il est plein. */
static int ajouter_copie(s_tokens *t, struct token *source, int type) {
    if (t->nb == t->capacite) {
        int nouv = 16;
        if (t->capacite > 0) {
            if (t->capacite > INT_MAX / 2) {
                return 0;
            }
            nouv = 2 * t->capacite;
        }
        struct token **tmp = realloc(t->jetons, nouv * sizeof(*tmp));
        if (tmp == NULL) {
            return 0;
        }
        t->jetons = tmp;
        t->capacite = nouv;
    }

    struct token *jeton = malloc(sizeof(*jeton));
    if (jeton == NULL) {
        return 0;
    }
    *jeton = *source;
    jeton->type = type;
    t->jetons[t->nb] = jeton;
    t->nb++;
    return 1;
}

/* Si un mot supprimé se retrouve collé à un autre mot, on les sépare. */
static int ajouter_mot(s_tokens *t, struct token *mot, int type) {
    if (t->nb > 0) {
        int dernier = t->jetons[t->nb - 1]->type;
        if (dernier != SPACE && dernier != SHORT_SPACE) {
            struct token espace = {0};
            espace.textOffset = mot->textOffset;
            espace.data.space[0] = ' ';
            if (!ajouter_copie(t, &espace, SHORT_SPACE)) {
                return 0;
            }
        }
    }
    return ajouter_copie(t, mot, type);
}

void tokens_liberer(s_tokens *tokens) {
    if (tokens == NULL) {
        return;
    }
    for (int i = 0; i < tokens->nb; i++) {
        free(tokens->jetons[i]);
    }
    free(tokens->jetons);
    free(tokens);
}

/* On garde uniquement les mots pour calculer la PLSC. */
static struct token **extraire_mots(s_tokens *texte, int *nb) {
    *nb = 0;
    struct token **mots = malloc(((size_t)texte->nb + 1) * sizeof(*mots));
    if (mots == NULL) {
        return NULL;
    }

    for (int i = 0; i < texte->nb; i++) {
        if (texte->jetons[i]->type == WORD) {
            mots[*nb] = texte->jetons[i];
            (*nb)++;
        }
    }
    return mots;
}

/* La case (i,j) est à l'indice i * colonnes + j. */
static int *matrice_plsc(struct token **a, int m, struct token **b, int n) {
    size_t lignes = (size_t)m + 1;
    size_t colonnes = (size_t)n + 1;
    if (lignes > SIZE_MAX / colonnes / sizeof(int)) {
        return NULL;
    }

    /* calloc initialise aussi la première ligne et la première colonne à 0. */
    int *lg = calloc(lignes * colonnes, sizeof(*lg));
    if (lg == NULL) {
        return NULL;
    }

    for (size_t i = 1; i < lignes; i++) {
        for (size_t j = 1; j < colonnes; j++) {
            size_t pos = i * colonnes + j;
            if (mots_egaux(a[i - 1], b[j - 1])) {
                lg[pos] = lg[pos - colonnes - 1] + 1;
            } else if (lg[pos - 1] > lg[pos - colonnes]) {
                lg[pos] = lg[pos - 1];
            } else {
                lg[pos] = lg[pos - colonnes];
            }
        }
    }
    return lg;
}

int plsc_longueur(s_tokens *reference, s_tokens *nouveau) {
    if (reference == NULL || nouveau == NULL) {
        return -1;
    }

    int m, n;
    struct token **a = extraire_mots(reference, &m);
    struct token **b = extraire_mots(nouveau, &n);
    int longueur = -1;

    if (a != NULL && b != NULL) {
        int *lg = matrice_plsc(a, m, b, n);
        if (lg != NULL) {
            longueur = lg[m * ((size_t)n + 1) + n];
            free(lg);
        }
    }
    free(a);
    free(b);
    return longueur;
}

/* On part de la dernière case et on note les opérations à l'envers. */
static int remonter_matrice(struct token **a, int m, struct token **b, int n,
                            int *lg, int *operations) {
    int i = m;
    int j = n;
    int nb = 0;
    size_t colonnes = (size_t)n + 1;

    while (i > 0 || j > 0) {
        size_t pos = i * colonnes + j;

        if (i == 0) {
            operations[nb] = INSERT;
            j--;
        } else if (j == 0) {
            operations[nb] = ERASE;
            i--;
        } else if (mots_egaux(a[i - 1], b[j - 1])) {
            operations[nb] = WORD;
            i--;
            j--;
        } else if (lg[pos] == lg[pos - colonnes - 1]) {
            // Les mots diffèrent et la diagonale conserve la longueur.
            operations[nb] = REPLACE;
            i--;
            j--;
        } else if (lg[pos - 1] >= lg[pos - colonnes]) {
            operations[nb] = INSERT;
            j--;
        } else {
            operations[nb] = ERASE;
            i--;
        }
        nb++;
    }
    return nb;
}

/* i parcourt les mots de référence, j les jetons du nouveau texte. */
static int construire_resultat(s_tokens *resultat, struct token **a,
                               s_tokens *nouveau, int *operations, int nb) {
    int i = 0;
    int j = 0;

    for (int k = nb - 1; k >= 0; k--) {
        int type = operations[k];
        if (type == ERASE) {
            if (!ajouter_mot(resultat, a[i], ERASE)) {
                return 0;
            }
        } else {
            // On recopie les espaces qui précèdent le prochain mot.
            while (j < nouveau->nb && nouveau->jetons[j]->type != WORD) {
                struct token *espace = nouveau->jetons[j];
                if (!ajouter_copie(resultat, espace, espace->type)) {
                    return 0;
                }
                j++;
            }
            if (j == nouveau->nb || !ajouter_mot(resultat, nouveau->jetons[j], type)) {
                return 0;
            }
            j++;
        }
        // Un mot inséré ne consomme aucun mot de la référence.
        if (type != INSERT) {
            i++;
        }
    }

    // Il peut rester des espaces, même si le texte ne contient aucun mot.
    while (j < nouveau->nb) {
        struct token *espace = nouveau->jetons[j];
        if (!ajouter_copie(resultat, espace, espace->type)) {
            return 0;
        }
        j++;
    }
    return 1;
}

s_tokens *texte_aligner(s_tokens *reference, s_tokens *nouveau) {
    if (reference == NULL || nouveau == NULL) {
        return NULL;
    }

    int m, n;
    struct token **a = extraire_mots(reference, &m);
    struct token **b = extraire_mots(nouveau, &n);
    if (a == NULL || b == NULL || m > INT_MAX - n) {
        free(a);
        free(b);
        return NULL;
    }

    int *lg = matrice_plsc(a, m, b, n);
    int *operations = malloc(((size_t)m + n + 1) * sizeof(*operations));
    s_tokens *resultat = calloc(1, sizeof(*resultat));
    int ok = 0;

    if (lg != NULL && operations != NULL && resultat != NULL) {
        int nb = remonter_matrice(a, m, b, n, lg, operations);
        ok = construire_resultat(resultat, a, nouveau, operations, nb);
    }

    free(lg);
    free(operations);
    free(a);
    free(b);

    if (!ok) {
        tokens_liberer(resultat);
        return NULL;
    }
    return resultat;
}
