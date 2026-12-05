# Follow

Projet en C réalisé dans le cadre de la Licence Informatique (L3) à l'Université de Bretagne Occidentale (UBO).

Le projet construit, étape par étape, les briques d'un outil de traitement de texte : une **liste chaînée générique**, une **table de hachage de mots**, puis un **découpage du texte en jetons** (mots et espaces). Chaque étape est validée par une suite de tests automatisés.

## Organisation

Le projet est découpé en trois jalons, chacun dans son propre dossier et compilable séparément.

| Dossier   | Module ajouté            | Contenu                                                                 |
|-----------|--------------------------|-------------------------------------------------------------------------|
| `jalon 1` | `list.c` / `list.h`      | Liste chaînée générique (`void *`)                                      |
| `jalon 2` | `strhash.c` / `strhash.h`| Table de hachage de chaînes, avec gestion des collisions par listes      |
| `jalon 3` | `text.c` / `text.h`      | Chargement d'un fichier texte et découpage en jetons                     |

### Jalon 1 : liste chaînée

Liste simplement chaînée qui peut stocker n'importe quel type de donnée :
- insertion en tête (`list_insert`) et en fin (`list_append`) ;
- insertion triée sans doublon (`list_orderedAppend`), avec une fonction de comparaison passée en paramètre ;
- lecture et modification d'un élément, suppression d'un élément ou de la tête ;
- libération complète de la liste (`list_destroy`).

### Jalon 2 : table de hachage

Table de hachage qui stocke des mots et s'appuie sur la liste du jalon 1 pour gérer les collisions :
- création et destruction de la table (`hash_create`, `hash_destroy`) ;
- insertion, recherche et suppression d'un mot (`hash_insert`, `hash_get`, `hash_delete`) ;
- statistiques sur le remplissage de la table (`hash_stats`).

### Jalon 3 : découpage du texte

- `texte_charger` : lit tout un fichier texte en mémoire ;
- `texte_decoup` : découpe le texte en jetons et enregistre chaque mot dans la table de hachage.

Chaque jeton garde son type et sa position (`textOffset`) dans le texte d'origine :

| Type          | Signification                                         |
|---------------|-------------------------------------------------------|
| `WORD`        | un mot                                                |
| `SHORT_SPACE` | un court groupe d'espaces, tabulations ou sauts de ligne |
| `SPACE`       | un groupe de séparateurs plus long                    |

La structure prévoit aussi les types `ERASE`, `INSERT`, `REPLACE` et `EMPTY` pour les étapes suivantes du projet.

## Compilation

Chaque jalon a son propre `makefile` et se compile avec `gcc -W -Wall -Werror` : aucun avertissement n'est toléré.

```bash
cd "jalon 3"
make          # compile l'exécutable jalon3
make clean    # supprime l'exécutable et les fichiers .o
```

## Utilisation

Les jalons 1 et 2 lancent directement leurs tests :

```bash
./jalon1
./jalon2
```

Le jalon 3 prend un fichier texte en argument. Le fichier `a.txt` fourni sert de texte de test :

```bash
./jalon3 a.txt
```

Exemple de sortie :

```
.......TESTS ......

OK Creation de la table de hachage
OK Chargement du fichier
OK Decoupage du texte
...

......BILAN DES TESTS ......
9 / 9 tests reussis
```

Le programme renvoie `0` si tous les tests passent, et `1` sinon.

## Auteurs

- Carl Chrys Nininahazwe ([CarlC44](https://github.com/CarlC44))
- Anthony Kanaan
