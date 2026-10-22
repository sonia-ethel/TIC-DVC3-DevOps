#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "my.h"

t_file  *file_new(const char *name)
{
    t_file  *file;

    file = malloc(sizeof(t_file));
    if (file == NULL)
        return (NULL);
    file->name = my_strdup(name);
    if (file->name == NULL)
    {
        free(file);
        return (NULL);
    }
    file->stat_ok = 0;
    file->next = NULL;
    return (file);
}

void file_insert_sorted(t_file **list, t_file *new)
{
    t_file  *current;

    if (*list == NULL || my_strcmp(new->name, (*list)->name) < 0)
    {
        new->next = *list;
        *list = new;
        return ;
    }
    current = *list;
    while (current->next != NULL
        && my_strcmp(new->name, current->next->name) >= 0)
        current = current->next;
    new->next = current->next;
    current->next = new;
}

void file_print_list(t_file *list, t_options *opts, const char *path)
{
    struct stat file_stat;
    char *full_path;

    if (opts->l) {
        my_putstr(1, "Permissions\t\tLiens\t\tProprietaire\t\tGroupe\t\t\tTaille\t\tDate\t\t\tNom\n");
    }
    

    while (list != NULL) {
        if (opts->l) {
            full_path = build_path(path, list->name);
            
            if (full_path != NULL && lstat(full_path, &file_stat) != -1) {
                print_permissions(&file_stat);
                my_putstr(1, "\t\t");
                
                print_hard_links(&file_stat);
                my_putstr(1, "\t\t");
                
                print_owner(&file_stat);
                my_putstr(1, "\t\t");
                print_group(&file_stat);
                my_putstr(1, "\t\t");
                
                print_file_size(&file_stat);
                my_putstr(1, "\t\t");
                
                print_date(&file_stat);
                my_putstr(1, "\t\t");
            }
            
            // 3. Ne pas oublier de libérer la mémoire !
            if (full_path != NULL) {
                free(full_path);
            }
        }

        my_putstr(1, list->name);
        if (opts->l) {
            my_putstr(1, "\n");
        } else {
            my_putstr(1, "  ");
        }

        list = list->next;
    }
    
    if (!opts->l) {
        my_putstr(1, "\n");
    }


    while (list != NULL) {
        if (opts->l) {
            full_path = build_path(path, list->name);

            if (full_path != NULL && lstat(full_path, &file_stat) != -1) {
                print_permissions(&file_stat);
                my_putstr(1, "\t");

                print_hard_links(&file_stat);
                my_putstr(1, "\t\t");

                print_owner(&file_stat);
                my_putstr(1, "\t\t");
                
                // --- Réintégration des éléments de la 2ème boucle ---
                print_group(&file_stat);
                my_putstr(1, "\t\t");
                
                print_file_size(&file_stat);
                my_putstr(1, "\t\t");
                
                print_date(&file_stat);
                my_putstr(1, "\t\t");
            }

            if (full_path != NULL) {
                free(full_path);
            }
        }

        // Affichage du nom et passage à la ligne/espacement
        my_putstr(1, list->name);
        if (opts->l) {
            my_putstr(1, "\n");
        } else {
            my_putstr(1, "  ");
        }

        list = list->next;
    }

    // Propreté du terminal : on ajoute un saut de ligne final global pour le mode normal
    if (!opts->l) {
        my_putstr(1, "\n");
        list = list->next;
    }
}

void file_free_list(t_file *list)
{
    t_file *next;

    while (list != NULL)
    {
        next = list->next;    // 1. On sauvegarde d'abord le pointeur suivant en mémoire sûre
        free(list->name);     // 2. On libère le nom
        free(list);           // 3. On libère le nœud actuel
        list = next;          // 4. On passe au suivant en toute sécurité
    }
}

void    file_reverse_list(t_file **list)
{
    t_file  *prev;
    t_file  *current;
    t_file  *next;

    prev = NULL;
    current = *list;
    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *list = prev;
}

static char *entry_path(const char *dir, const char *name)
{
    if (dir == NULL || my_strcmp(dir, ".") == 0)
        return (my_strdup(name));
    return (build_path(dir, name));
}

static int  file_load_stat(t_file *file, const char *dir, t_options *opts)
{
    char    *path;
    int     ret;

    path = entry_path(dir, file->name);
    if (path == NULL)
        return (-1);
    if (opts->L)
        ret = stat(path, &file->st);
    else
        ret = lstat(path, &file->st);
    file->stat_ok = (ret != -1);
    if (ret == -1)
    {
        print_access_error(path, errno);
        if (lstat(path, &file->st) == -1)
            file->st.st_mode = 0;
        file->st.st_mtim.tv_sec = 0;
        file->st.st_mtim.tv_nsec = 0;
    }
    free(path);
    return (ret);
}

int     file_load_all(t_file *list, const char *dir, t_options *opts)
{
    int     status;

    status = 0;
    if (!opts->l && !opts->t && !opts->R)
        return (status);
    while (list != NULL)
    {
        if (file_load_stat(list, dir, opts) == -1)
            status = 1;
        list = list->next;
    }
    return (status);
}

static int  file_is_newer(t_file *a, t_file *b)
{
    if (a->st.st_mtim.tv_sec != b->st.st_mtim.tv_sec)
        return (a->st.st_mtim.tv_sec > b->st.st_mtim.tv_sec);
    return (a->st.st_mtim.tv_nsec > b->st.st_mtim.tv_nsec);
}

static void file_insert_by_time(t_file **sorted, t_file *new)
{
    t_file  *current;

    if (*sorted == NULL || file_is_newer(new, *sorted))
    {
        new->next = *sorted;
        *sorted = new;
        return ;
    }
    current = *sorted;
    while (current->next != NULL && !file_is_newer(new, current->next))
        current = current->next;
    new->next = current->next;
    current->next = new;
}

void    file_sort_by_time(t_file **list)
{
    t_file  *sorted;
    t_file  *current;
    t_file  *next;

    sorted = NULL;
    current = *list;
    while (current != NULL)
    {
        next = current->next;
        file_insert_by_time(&sorted, current);
        current = next;
    }
    *list = sorted;
}
