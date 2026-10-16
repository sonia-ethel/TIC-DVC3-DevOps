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

void    file_print_list(t_file *list)
{
    while (list != NULL)
    {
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
