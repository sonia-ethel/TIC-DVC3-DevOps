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

void    file_insert_sorted(t_file **list, t_file *new)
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

void file_print_list(t_file *list)
{
    // 1. Affichage de l'en-tête (AVANT la boucle)
    my_putstr(1, "Permissions\t\tLiens\t\tProprietaire\t\tGroupe\t\t\tTaille\t\tDate\t\t\tNom\n");

while (list != NULL) {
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

        my_putstr(1, list->name);
        my_putstr(1, "\n");
        
        list = list->next;
    }
}

void    file_free_list(t_file *list)
{
    t_file  *next;

    while (list != NULL)
    {
        next = list->next;
        free(list->name);
        free(list);
        list = next;
    }
}

