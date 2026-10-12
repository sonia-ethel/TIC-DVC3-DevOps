#include <dirent.h>
#include <unistd.h>
#include "my.h"

#define SUCCESS 0
#define FAIL 1

static void my_ls(const char *path)
{
    DIR             *dir;
    struct dirent   *entry;
    t_file          *list;
    t_file          *new;

    list = NULL;
    dir = opendir(path);
    if (dir == NULL)
        return ;
    while ((entry = readdir(dir)) != NULL)
    {
        if (entry->d_name[0] != '.')
        {
            new = file_new(entry->d_name);
            if (new != NULL)
                file_insert_sorted(&list, new);
        }
    }
    closedir(dir);
    file_print_list(list);
    file_free_list(list);
}

static void print_dirs(t_file *dirs, int has_files, int multiple)
{
    t_file  *current;

    current = dirs;
    while (current != NULL)
    {
        if (current != dirs || has_files)
            my_putstr(1, "\n");
        if (multiple)
        {
            my_putstr(1, current->name);
            my_putstr(1, ":\n");
        }
        my_ls(current->name);
        current = current->next;
    }
}

static int  process_args(int argc, char **argv)
{
    t_file  *files;
    t_file  *dirs;
    int     status;
    int     i;

    if (optind >= argc)
    {
        my_ls(".");
        return (SUCCESS);
    }
    files = NULL;
    dirs = NULL;
    status = SUCCESS;
    i = optind;
    while (i < argc)
    {
        if (sort_arg(argv[i], &files, &dirs) == -1)
            status = 2;
        i++;
    }
    file_print_list(files);
    print_dirs(dirs, files != NULL, (argc - optind) > 1);
    file_free_list(files);
    file_free_list(dirs);
    return (status);
}

int main(int argc, char *argv[])
{
    t_options   opts;

    if (parse_options(argc, argv, &opts) == -1)
        return (2);
    return (process_args(argc, argv));
}
