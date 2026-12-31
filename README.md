# Follow — Comparaison de textes en C

Follow compare deux fichiers texte **mot par mot** et affiche les suppressions, les remplacements et les ajouts. Il s’appuie sur la **plus longue sous-séquence commune** (PLSC) pour retrouver les mots qui restent dans le même ordre, même lorsque d’autres mots les séparent.

| Version | Texte |
| --- | --- |
| Référence | le petit chat dort sur le canapé |
| Nouvelle version | le chat joue sur le canapé bleu |

```text
Longueur de la PLSC : 5
le [-petit-] chat [~joue~] sur le canapé [+bleu+]
```

Dans cet exemple, « petit » disparaît, « dort » devient « joue » et « bleu » est ajouté. Les cinq mots conservés dans l’ordre forment la séquence « le chat sur le canapé ».

## Démarrage rapide

Un terminal Linux ou WSL avec Git, GCC et Make suffit. Chaque jalon possède son propre `makefile`. Pour comparer deux fichiers, on peut compiler directement le quatrième.

```sh
git clone https://github.com/CarlC44/Follow.git
cd Follow
make -C "jalon 4"
"./jalon 4/jalon4" "jalon 4/reference.txt" "jalon 4/nouveau.txt"
```

Pour comparer vos propres fichiers, passez d’abord le texte de référence, puis la nouvelle version. Les commandes suivantes s’exécutent depuis la racine du dépôt.

```sh
"./jalon 4/jalon4" ancien.txt revision.txt
```

### Lire le résultat

| Affichage | Jeton | Interprétation |
| --- | --- | --- |
| `chat` | `WORD` | Mot commun aux deux versions |
| `[-petit-]` | `ERASE` | Mot supprimé du texte de référence |
| `[~joue~]` | `REPLACE` | Nouveau mot qui remplace l’ancien |
| `[+bleu+]` | `INSERT` | Mot ajouté dans la nouvelle version |

## Les quatre jalons

Ce projet a été réalisé en binôme en troisième année de licence informatique à l’Université de Bretagne Occidentale (UBO). Chaque dossier contient les sources nécessaires pour compiler le jalon correspondant.

| Dossier | Module principal | Rôle |
| --- | --- | --- |
| [Jalon 1](./jalon%201/) | `list.c` et `list.h` | Manipuler des listes simplement chaînées génériques avec `void *` et insérer des éléments triés sans doublon. |
| [Jalon 2](./jalon%202/) | `strhash.c` et `strhash.h` | Stocker des chaînes dans une table de hachage, gérer les collisions par listes et mesurer le remplissage de la table. |
| [Jalon 3](./jalon%203/) | `text.c` et `text.h` | Charger un fichier, séparer les mots des espaces et mémoriser la position de chaque jeton. |
| [Jalon 4](./jalon%204/) | `align.c` et `align.h` | Calculer la PLSC et construire le texte aligné à partir des deux versions. |

### Du fichier aux jetons

`texte_charger()` lit le fichier en mémoire. `texte_decoup()` regroupe ensuite les caractères consécutifs de même catégorie. Chaque jeton conserve sa position de départ en octets dans `textOffset`.

- `WORD` représente un mot. Les deux textes partagent une table de hachage afin de réutiliser la même chaîne pour les mots identiques.
- `SHORT_SPACE` contient de 1 à 3 séparateurs. La quatrième case de `space[4]` permet de terminer la chaîne par `\0`.
- `SPACE` représente un groupe d’au moins 4 séparateurs.

Les séparateurs reconnus sont l’espace, la tabulation (`\t`) et le saut de ligne (`\n`). La comparaison distingue les majuscules des minuscules et conserve la ponctuation.

> **Fins de ligne Windows.** Avec des fichiers en CRLF, le caractère `\r` reste attaché au dernier mot de chaque ligne. Dans l’exemple fourni, `fichier\r` et `fichier` sont alors différents. La longueur affichée est de 6 avec ces fins de ligne et de 7 avec des fins de ligne LF.

### Des jetons à l’alignement

1. `extraire_mots()` sélectionne les mots. Les espaces ne comptent pas dans la longueur de la PLSC.
2. `matrice_plsc()` calcule par programmation dynamique la longueur de la PLSC pour chaque paire de préfixes des deux textes.
3. `remonter_matrice()` part de la dernière case et enregistre les opérations en sens inverse. Deux mots différents peuvent former un remplacement si la diagonale conserve la longueur de la PLSC.
4. `construire_resultat()` remet les opérations dans l’ordre de lecture et réintroduit les espaces du nouveau texte.

Pour deux textes de `m` et `n` mots, la matrice contient `(m + 1) × (n + 1)` entiers. Sa taille limite les comparaisons sur de longs documents.

## Lancer les tests

Les deux premiers jalons exécutent leurs tests sans argument. Le troisième vérifie le fichier texte passé en argument.

```sh
make -C "jalon 1"
"./jalon 1/jalon1"

make -C "jalon 2"
"./jalon 2/jalon2"

make -C "jalon 3"
"./jalon 3/jalon3" "jalon 3/a.txt"
```

Le jalon 3 recalcule le nombre de groupes directement à partir du texte. Il vérifie aussi la reconstruction du fichier, les positions, les types, l’alternance entre mots et espaces et le partage des mots en mémoire. On peut donc changer de fichier sans modifier les valeurs attendues dans le code.

Avec `a.txt`, le bilan est le suivant.

```text
9 / 9 tests reussis
```

Pour supprimer les fichiers objets et l’exécutable d’un jalon, utilisez sa cible `clean`. Par exemple, pour le jalon 4, lancez `make -C "jalon 4" clean`.

## Auteurs

- Carl Chrys Nininahazwe ([@CarlC44](https://github.com/CarlC44))
- Anthony Kanaan
