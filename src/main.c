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

int main(int argc, char *argv[])
{
    t_options   opts;

    if (parse_options(argc, argv, &opts) == -1)
        return (2);
    my_ls(optind < argc ? argv[optind] : ".");
    return (SUCCESS);
}