#ifndef MY_H_
#define MY_H_

#include <stddef.h>
#include <sys/stat.h> // Ajout pour reconnaitre 'struct stat'

typedef struct s_file
{
    char            *name;
    struct stat     st;
    struct s_file   *next;
}               t_file;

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
void    file_print_list(t_file *list, t_options *opts);
void    file_free_list(t_file *list);
void    my_put_nbr(long nb);
void    file_reverse_list(t_file **list);
void    file_sort_by_time(t_file **list, const char *dir);
int     parse_options(int argc, char **argv, t_options *opts);
int     sort_arg(const char *path, t_file **files, t_file **dirs);

// Tes nouvelles fonctions pour l'option -l
void    print_permissions(struct stat *file_stat);
void    print_file_size(struct stat *file_stat);
void    print_hard_links(struct stat *file_stat);
void    print_owner(struct stat *file_stat);
void    print_group(struct stat *file_stat);
void    print_date(struct stat *file_stat);
void    print_hard_links(struct stat *file_stat);
char    *build_path(const char *dir, const char *name);

#endif