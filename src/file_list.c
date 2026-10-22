#include <stdlib.h>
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

void file_print_list(t_file *list, t_options *opts)
{
    // N'afficher l'en-tête que si l'option -l est activée
    if (opts->l) {
        my_putstr(1, "Permissions\t\tLiens\t\tProprietaire\t\tGroupe\t\t\tTaille\t\tDate\t\t\tNom\n");
    }

while (list != NULL) {
        // N'extraire et afficher les détails que si l'option -l est activée
        if (opts->l) {
            struct stat file_stat;
        
        if (lstat(list->name, &file_stat) != -1) {
            print_permissions(&file_stat);
            my_putstr(1, "\t\t");

            //--- Affichage des liens ---
            print_hard_links(&file_stat);
            my_putstr(1, "\t\t");
            
            // Affichage du propriétaire
            print_owner(&file_stat);
            my_putstr(1, "\t\t"); 
            
            // Affichage du groupe
            print_group(&file_stat);
            my_putstr(1, "\t\t");
            
            print_file_size(&file_stat);
            my_putstr(1, "\t\t"); // Un seul \t suffit souvent avant la date
            
            print_date(&file_stat);
            my_putstr(1, "\t\t");
}
        }

        my_putstr(1, list->name);
        
        // Gestion de l'espacement selon l'option
        if (opts->l) {
            my_putstr(1, "\n"); // Si -l : on passe à la ligne
        } else {
            my_putstr(1, "  "); // Si normal : on sépare par deux espaces (ou un "\t")
        }
        
        list = list->next;
    }

    // Propreté du terminal : on ajoute un saut de ligne final global pour le mode normal
    if (!opts->l) {
        my_putstr(1, "\n");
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

static void file_load_stat(t_file *file, const char *dir)
{
    char    *path;
    int     ret;

    ret = -1;
    if (dir == NULL)
        ret = lstat(file->name, &file->st);
    else
    {
        path = build_path(dir, file->name);
        if (path != NULL)
        {
            ret = lstat(path, &file->st);
            free(path);
        }
    }
    if (ret == -1)
    {
        file->st.st_mtim.tv_sec = 0;
        file->st.st_mtim.tv_nsec = 0;
    }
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

void    file_sort_by_time(t_file **list, const char *dir)
{
    t_file  *sorted;
    t_file  *current;
    t_file  *next;

    current = *list;
    while (current != NULL)
    {
        file_load_stat(current, dir);
        current = current->next;
    }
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
