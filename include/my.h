#ifndef MY_H_
#define MY_H_

#include <stddef.h>

typedef struct s_file
{
    char            *name;
    struct s_file   *next;
}                   t_file;

size_t  my_strlen(const char *str);
void    my_putstr(int fd, const char *str);
int     my_strcmp(const char *s1, const char *s2);
char    *my_strdup(const char *src);
t_file  *file_new(const char *name);
void    file_insert_sorted(t_file **list, t_file *new);
void    file_print_list(t_file *list);
void    file_free_list(t_file *list);

#endif