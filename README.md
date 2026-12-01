# my_ls

Réimplémentation de la commande `ls` en C (projet ETNA DVC3).
Le programme se comporte comme le vrai `ls` avec l'option `-1` (une entrée par ligne) : même sortie, mêmes messages d'erreur et même code de retour.

## Compilation

Le projet compile sous Debian 10 avec `-Wall -Wextra -Werror`.

```
make          # compile et crée le binaire my_ls
make clean    # supprime les fichiers objets
make fclean   # supprime les objets et le binaire
make re       # fclean puis all
```

Un `Dockerfile` (Debian 10, gcc, make, valgrind) est fourni pour retrouver l'environnement de rendu :

```
docker build -t myls .
docker run -it -v "$PWD":/myls myls bash
```

## Utilisation

```
./my_ls [options] [fichier ou dossier ...]
```

Sans argument, `my_ls` liste le dossier courant. Les options sont passées séparément (`-l -a`, pas `-la`) et dans n'importe quel ordre, avant les arguments.

| Option | Effet |
|---|---|
| `-l` | Format long : droits, liens, propriétaire, groupe, taille, date |
| `-R` | Parcours récursif des sous-dossiers |
| `-r` | Inverse l'ordre d'affichage |
| `-d` | Liste les dossiers eux-mêmes, pas leur contenu |
| `-t` | Tri par date de modification (le plus récent d'abord) |
| `-a` | Affiche tous les fichiers, y compris `.` et `..` |
| `-A` | Affiche les fichiers cachés, sauf `.` et `..` |
| `-L` | Suit les liens symboliques |

Exemples :

```
./my_ls -l -R
./my_ls -l /dev/ /usr/sbin
./my_ls -t -r ./lib
```

### Codes de retour

| Code | Signification |
|---|---|
| 0 | Succès |
| 1 | Erreur mineure (ex. fichier illisible dans un sous-dossier) |
| 2 | Erreur grave (argument inexistant, option invalide) |

## Structure du projet

| Fichier | Rôle |
|---|---|
| `include/my.h` | Structures et prototypes partagés |
| `src/main.c` | Point d'entrée, listage des dossiers, récursion `-R` |
| `src/options.c` | Lecture des options avec `getopt` (`parse_options`) |
| `src/args.c` | Sépare les arguments en fichiers et en dossiers (`sort_arg`) |
| `src/file_list.c` | Liste chaînée : insertion triée, tri par date, inversion, `stat` |
| `src/my_ls_l.c` | Affichage du format long (`print_long_list`) |
| `src/my_ls_l_fields.c` | Droits, date et largeur des colonnes du format long |
| `src/my_str.c` | Fonctions de chaînes (`my_strlen`, `my_strcmp`, `my_putstr`...) |
| `tests/test_my_ls.sh` | Script de test : compare `my_ls` au vrai `ls -1` |
| `Makefile` | Règles `all`, `clean`, `fclean`, `re` |
| `Dockerfile` | Environnement Debian 10 |

Chemin d'exécution : `main` -> `parse_options` -> `process_args` (`sort_arg`) -> `my_ls` (`read_dir`, `file_load_all`, tris) -> `file_print_list`.

Les trois structures principales (dans `my.h`) :

- `t_options` : un champ par option, valeur 0 ou 1
- `t_file` : maillon de la liste chaînée (nom, `struct stat`, `stat_ok`, suivant)
- `t_ls` : état partagé pendant la récursion (premier affichage, en-têtes de dossier)

## Ajouter une option

Exemple avec une option `-S` (tri par taille) :

1. **`include/my.h`** : ajouter `int S;` dans `t_options`, et le prototype de la nouvelle fonction (`void file_sort_by_size(t_file **list);`).
2. **`src/options.c`** : mettre `opts->S = 0;` dans `init_options`, ajouter `else if (c == 'S') opts->S = 1;` dans `set_option`, et ajouter `S` à la chaîne de `getopt` (`"lRrdtaALS"`).
3. **`src/file_list.c`** : écrire `file_sort_by_size`, sur le modèle de `file_sort_by_time` en comparant `st.st_size`.
4. **`src/main.c`** : appeler la fonction dans `my_ls` et dans `print_args`, à côté du tri par date et avant l'inversion `-r`.
5. **`file_load_all`** (dans `src/file_list.c`) : si l'option a besoin des informations de `stat`, l'ajouter à la condition (`&& !opts->S`). Sinon `stat` n'est jamais lu et l'option ne fait rien, sans aucune erreur.

Ne pas oublier d'ajouter les fichiers `.c` éventuels au `Makefile`.

## Tests

Le script `tests/test_my_ls.sh` lance `my_ls` et `ls -1` sur les mêmes arguments et compare la sortie standard, les messages d'erreur et le code de retour. Il vérifie aussi le Makefile (flags et règles), les fonctions autorisées (`nm -u`) et les fuites mémoire avec valgrind.

```
bash tests/test_my_ls.sh        # OK / KO pour chaque test
bash tests/test_my_ls.sh -v     # affiche aussi les différences
```

Pour tester une nouvelle option, ajouter une section dans le script :

```
section "-S (tri par taille)"
check -S
check -S -r
check -S d vide a
check -l -S
check -R -S
```

Penser aux combinaisons avec `-r`, `-l` et `-R`.

## Contraintes du sujet

- Fonctions autorisées : `opendir`, `readdir`, `closedir`, `stat`, `lstat`, `getpwuid`, `getgrgid`, `getcwd`, `ctime`, `ctime_r`, `strftime`, `localtime`, `localtime_r`, `readlink`, `getopt`, `malloc`, `free`, `errno`, `strerror`, `write`.
- Interdit : `exec`, `system` et tout appel à un binaire externe.

## 🔗 Perspective Embarqué & Robotique

Ce projet est volontairement bas niveau : pas de framework, pas de ramasse-miettes, juste du C et les appels système de base (`opendir`, `stat`, `getopt`...). C'est exactement le terrain de l'embarqué et de la robotique : la plupart des systèmes temps réel et des microcontrôleurs qui pilotent des capteurs ou des moteurs tournent en C (ou C++), avec une gestion manuelle et rigoureuse de la mémoire — ce que ce projet m'a fait pratiquer directement (les tests avec `valgrind` traquent justement les fuites mémoire, un risque critique sur un système embarqué qui tourne en continu, sans jamais redémarrer). Comprendre comment un programme lit le système de fichiers et les métadonnées (droits, dates, liens) sans bibliothèque haut niveau est aussi une base utile pour écrire des outils de diagnostic ou des pilotes simples sur une carte embarquée ou un robot.
