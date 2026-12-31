/*------------------------------------------------

Développeur 1 : Carl Chrys Nininahazwe

Développeur 2 : Anthony Kanaan



*/
/*----------------------------------------------------------*/
#ifndef ALIGN_H
#define ALIGN_H

#include "text.h"

/* Longueur de la plus longue sous-séquence commune (PLSC) entre les
   mots du texte de référence et ceux du nouveau texte.
   Seuls les jetons WORD sont comparés, les espaces sont ignorés.
   Renvoie -1 si un des deux tableaux est NULL. */
int plsc_longueur(s_tokens *reference, s_tokens *nouveau);

/* Construit un nouveau tableau de jetons alignés :
     WORD    : mot commun aux deux textes
     ERASE   : mot du texte de référence supprimé
     INSERT  : mot du nouveau texte inséré
     REPLACE : mot du nouveau texte qui remplace un mot de référence
               (data.word contient le nouveau mot)
   Les espaces (SHORT_SPACE / SPACE) sont repris du nouveau texte.
   Les mots pointent sur les chaînes uniques de la table de hachage :
   ils ne doivent pas être libérés individuellement.
   Renvoie NULL en cas d'erreur d'allocation. */
s_tokens *texte_aligner(s_tokens *reference, s_tokens *nouveau);

/* Libère un tableau de jetons construit par texte_aligner
   (les jetons et le tableau, mais pas les mots partagés). */
void tokens_liberer(s_tokens *tokens);

#endif
