#!/bin/bash
#
# Teste my_ls en le comparant au vrai ls (avec -1, comme demande par le sujet).
# Pour chaque commande, on compare : la sortie, les messages d'erreur
# et le code de sortie.
#
# Usage (depuis la racine du projet) :
#   bash tests/test_my_ls.sh        affiche OK / KO pour chaque test
#   bash tests/test_my_ls.sh -v     affiche aussi les differences en cas de KO

VERBOSE=0
[ "$1" = "-v" ] && VERBOSE=1

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
MY_LS="$ROOT/my_ls"
OK=0
KO=0

GREEN="\033[32m"
RED="\033[31m"
BOLD="\033[1m"
RESET="\033[0m"

ok() { OK=$((OK + 1)); echo -e "  ${GREEN}OK${RESET}  $1"; }
ko() { KO=$((KO + 1)); echo -e "  ${RED}KO${RESET}  $1"; }
section() { echo -e "\n${BOLD}== $1${RESET}"; }

# ---------------------------------------------------------------------------
section "Compilation et Makefile"

cd "$ROOT" || exit 1
if make re 2>&1 | grep -qE "error:|warning:|Error"; then
    ko "make re compile sans warning (-Wall -Wextra -Werror)"
    make re 2>&1 | grep -E "error:|warning:" | head -10
    echo -e "\n${RED}Compilation impossible, arret des tests.${RESET}"
    exit 1
fi
ok "make re compile sans warning (-Wall -Wextra -Werror)"

grep -q -- "-Wall" Makefile && grep -q -- "-Wextra" Makefile \
    && grep -q -- "-Werror" Makefile \
    && ok "CFLAGS contient -Wall -Wextra -Werror" \
    || ko "CFLAGS contient -Wall -Wextra -Werror"

make clean > /dev/null 2>&1
[ -z "$(find src -name '*.o')" ] && [ -x my_ls ] \
    && ok "make clean supprime les .o et garde my_ls" \
    || ko "make clean supprime les .o et garde my_ls"

make fclean > /dev/null 2>&1
[ ! -e my_ls ] && ok "make fclean supprime my_ls" || ko "make fclean supprime my_ls"

make all > /dev/null 2>&1
[ -x my_ls ] && ok "make all cree my_ls" || ko "make all cree my_ls"

# ---------------------------------------------------------------------------
section "Fonctions autorisees"

ALLOWED="opendir readdir closedir stat lstat __xstat __lxstat getpwuid getgrgid \
getcwd ctime ctime_r strftime localtime localtime_r readlink getopt malloc \
free __errno_location strerror write __libc_start_main"
FORBIDDEN=""
for f in $(nm -u my_ls | awk '{print $2}' | sed 's/@.*//'); do
    case "$f" in __gmon_start__|_ITM_*|__cxa_*) continue ;; esac
    echo " $ALLOWED " | grep -q " $f " || FORBIDDEN="$FORBIDDEN $f"
done
[ -z "$FORBIDDEN" ] && ok "seulement des fonctions autorisees" \
    || ko "fonctions non autorisees :$FORBIDDEN"

# ---------------------------------------------------------------------------
# Dossier de test avec des fichiers prepares
T=$(mktemp -d)
OUT=$(mktemp -d)
cd "$T" || exit 1
touch a
echo "bonjour le monde" > b
touch -d "2018-03-05 10:00" vieux
touch -d "2030-01-01" futur
touch -d "2023-01-01 12:00" egal_c egal_a egal_b
touch .cache
mkdir -p d/sous vide ferme
touch d/x d/sous/y
touch -d "2019-01-01" d/x
ln -s d liend
ln -s b lienb
ln -s /nulle/part casse
ln -s .. d/boucle
mkfifo tube
chmod 4755 a
chmod 1777 vide
chmod 000 ferme

# Le vrai ls ajoute un "+" apres les droits des fichiers qui ont des ACL
# (impossible a detecter avec les fonctions autorisees) : on l'ignore pour /dev.
acl() {
    case "$*" in
        */dev*) sed -E 's/^(.{10})[+ ] /\1 /' ;;
        *) cat ;;
    esac
}

check() {
    "$MY_LS" "$@" > "$OUT/m.out" 2> "$OUT/m.err"
    mc=$?
    LC_ALL=C ls -1 "$@" 2> "$OUT/l.err" | acl "$@" > "$OUT/l.out"
    lc=${PIPESTATUS[0]}
    sed -i 's/^ls: /my_ls: /' "$OUT/l.err"
    if cmp -s "$OUT/m.out" "$OUT/l.out" \
        && cmp -s <(sort "$OUT/m.err") <(sort "$OUT/l.err") \
        && [ "$mc" = "$lc" ]
    then
        ok "my_ls $*"
    else
        ko "my_ls $*   (code de sortie : my_ls=$mc, ls=$lc)"
        if [ $VERBOSE = 1 ]; then
            diff "$OUT/m.out" "$OUT/l.out" | head -10 | sed 's/^/        /'
            diff <(sort "$OUT/m.err") <(sort "$OUT/l.err") | head -4 | sed 's/^/        /'
        fi
    fi
}

# ---------------------------------------------------------------------------
section "Sans option"
check
check d
check a d vide
check /etc/apt

section "-a (fichiers caches)"
check -a
check -a d

section "-A (fichiers caches sans . et ..)"
check -A
check -A d

section "-r (ordre inverse)"
check -r
check -r a b vieux
check -r d vide a

section "-t (tri par date)"
check -t
check -t vieux a futur
check -t egal_c egal_a egal_b
check -t /usr/bin

section "-d (dossiers eux-memes)"
check -d
check -d d vide a
check -d liend

section "-l (format long)"
check -l
check -l d
check -l vide
check -l a b lienb casse tube
check -l a d
check -l liend
check -l /etc
check -l /tmp
check -l /dev/ /usr/sbin

section "-R (recursif)"
check -R
check -R d
check -R a d vide
check -R vide

section "-L (suivre les liens)"
check -L
check -L liend lienb
check -L casse
check -L liend lienb casse

section "Combinaisons"
check -t -r
check -r -t -a
check -l -a
check -l -t -r
check -l -R
check -l -d d vide
check -R -t -r
check -R -a
check -R -d d
check -L -l
check -L -t
check -L -R
check -L -l -R
check -L -A -R

section "Erreurs"
check inexistant
check inexistant a
check ferme
check d ferme

# Le message d'une option invalide 
"$MY_LS" -z > "$OUT/m.out" 2> "$OUT/m.err"
mc=$?
[ $mc = 2 ] && grep -q "invalid option -- 'z'" "$OUT/m.err" && [ ! -s "$OUT/m.out" ] \
    && ok "my_ls -z (option invalide : message d'erreur et code 2)" \
    || ko "my_ls -z (option invalide : message d'erreur et code 2)"

# ---------------------------------------------------------------------------
section "Memoire (valgrind)"
if command -v valgrind > /dev/null; then
    valgrind --leak-check=full --error-exitcode=42 "$MY_LS" -L -l -R -a . \
        > /dev/null 2>&1
    [ $? -ne 42 ] && ok "aucune fuite ni erreur memoire (-L -l -R -a)" \
        || ko "valgrind a trouve un probleme (-L -l -R -a)"
else
    echo "  valgrind non installe, test ignore"
fi

# ---------------------------------------------------------------------------
chmod 755 ferme
cd / && rm -rf "$T" "$OUT"

echo
if [ $KO = 0 ]; then
    echo -e "${GREEN}${BOLD}Resultat : $OK OK, $KO KO${RESET}"
else
    echo -e "${RED}${BOLD}Resultat : $OK OK, $KO KO${RESET}"
    [ $VERBOSE = 0 ] && echo "Relance avec -v pour voir les differences."
fi
[ $KO = 0 ]
