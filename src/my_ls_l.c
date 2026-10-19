#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <stddef.h>
#include <time.h>
#include <unistd.h>
#include "my.h"

void print_permissions(struct stat *file_stat) {
    // 1. Détermination du type (dossier 'd', lien 'l', ou fichier '-')
    if (S_ISDIR(file_stat->st_mode)) my_putstr(1, "d");
    else if (S_ISLNK(file_stat->st_mode)) my_putstr(1, "l");
    else my_putstr(1, "-");

    // 2. Permissions du propriétaire (User)
    my_putstr(1, (file_stat->st_mode & S_IRUSR) ? "r" : "-");
    my_putstr(1, (file_stat->st_mode & S_IWUSR) ? "w" : "-");
    my_putstr(1, (file_stat->st_mode & S_IXUSR) ? "x" : "-");

    // 3. Permissions du groupe (Group)
    my_putstr(1, (file_stat->st_mode & S_IRGRP) ? "r" : "-");
    my_putstr(1, (file_stat->st_mode & S_IWGRP) ? "w" : "-");
    my_putstr(1, (file_stat->st_mode & S_IXGRP) ? "x" : "-");

    // 4. Permissions des autres (Other)
    my_putstr(1, (file_stat->st_mode & S_IROTH) ? "r" : "-");
    my_putstr(1, (file_stat->st_mode & S_IWOTH) ? "w" : "-");
    my_putstr(1, (file_stat->st_mode & S_IXOTH) ? "x" : "-");
}

void print_owner(struct stat *file_stat) {
    struct passwd *pwd = getpwuid(file_stat->st_uid);
    if (pwd != NULL) {
        my_putstr(1, pwd->pw_name);
    } else {
        my_put_nbr(file_stat->st_uid); // Sécurité si le nom n'est pas trouvé
    }
}

void print_group(struct stat *file_stat) {
    struct group *grp = getgrgid(file_stat->st_gid);
    if (grp != NULL) {
        my_putstr(1, grp->gr_name);
    } else {
        my_put_nbr(file_stat->st_gid); // Sécurité si le nom n'est pas trouvé
    }
}

void print_hard_links(struct stat *file_stat) {
    my_putstr(1, " "); // Espace pour séparer des permissions
    my_put_nbr(file_stat->st_nlink);
}

void print_date(struct stat *file_stat) {
    char *time_str;
    
    // Convertit le timestamp en chaîne lisible
    time_str = ctime(&file_stat->st_mtime);

    if (time_str != NULL) {
        write(1, time_str + 4, 12);
    }
}

void print_file_size(struct stat *file_stat) {
    my_put_nbr(file_stat->st_size);
    my_putstr(1, " "); // Un espace avant d'afficher la date et le nom
}
