#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include "my.h"

void    print_access_error(const char *path, int err)
{
    my_putstr(2, "my_ls: cannot access '");
    my_putstr(2, path);
    my_putstr(2, "': ");
    my_putstr(2, strerror(err));
    my_putstr(2, "\n");
}

static void follow_if_dir(const char *path, struct stat *st)
{
    struct stat target;

    if (stat(path, &target) != -1 && S_ISDIR(target.st_mode))
        *st = target;
}

static int  arg_stat(const char *path, struct stat *st, t_options *opts)
{
    if (opts->L)
        return (stat(path, st));
    if (lstat(path, st) == -1)
        return (-1);
    if (S_ISLNK(st->st_mode) && !opts->l && !opts->d)
        follow_if_dir(path, st);
    return (0);
}

int     sort_arg(const char *path, t_file **files, t_file **dirs,
    t_options *opts)
{
    struct stat st;
    t_file      *new;

    if (arg_stat(path, &st, opts) == -1)
    {
        print_access_error(path, errno);
        return (-1);
    }
    new = file_new(path);
    if (new == NULL)
        return (-1);
    new->st = st;
    new->stat_ok = 1;
    if (S_ISDIR(st.st_mode))
        file_insert_sorted(dirs, new);
    else
        file_insert_sorted(files, new);
    return (0);
}