#ifndef MY_H_
#define MY_H_

#include <stddef.h>

typedef struct s_file
{
    char            *name;
    struct s_file   *next;
}                   t_file;


typedef struct s_options
{
    int l;
    int R;
    int r;
    int d;
    int t;
    int a;
    int A;
    int L;
}       t_options;

size_t  my_strlen(const char *str);
void    my_putstr(int fd, const char *str);
int     my_strcmp(const char *s1, const char *s2);
char    *my_strdup(const char *src);
t_file  *file_new(const char *name);
void    file_insert_sorted(t_file **list, t_file *new);
void    file_print_list(t_file *list);
void    file_free_list(t_file *list);
void    file_reverse_list(t_file **list);
int     parse_options(int argc, char **argv, t_options *opts);
int     sort_arg(const char *path, t_file **files, t_file **dirs);

#endif