#include <stdlib.h>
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