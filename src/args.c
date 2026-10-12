#include <sys/stat.h>
#include <errno.h>
#include <string.h>
#include "my.h"

static void print_access_error(const char *path, int err)
{
    my_putstr(2, "my_ls: cannot access '");
    my_putstr(2, path);
    my_putstr(2, "': ");
    my_putstr(2, strerror(err));
    my_putstr(2, "\n");
}

int     sort_arg(const char *path, t_file **files, t_file **dirs)
{
    struct stat st;
    t_file      *new;

    if (lstat(path, &st) == -1)
    {
        print_access_error(path, errno);
        return (-1);
    }
    new = file_new(path);
    if (new == NULL)
        return (-1);
    if (S_ISDIR(st.st_mode))
        file_insert_sorted(dirs, new);
    else
        file_insert_sorted(files, new);
    return (0);
}