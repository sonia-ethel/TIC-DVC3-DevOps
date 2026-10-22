#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include "my.h"

#define SUCCESS 0
#define FAIL 1

static int  is_visible(const char *name, t_options *opts)
{
    if (name[0] != '.')
        return (1);
    if (opts->a)
        return (1);
    if (opts->A && my_strcmp(name, ".") != 0 && my_strcmp(name, "..") != 0)
        return (1);
    return (0);
}

static void my_ls(const char *path, t_options *opts)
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
        if (is_visible(entry->d_name, opts))
        {
            new = file_new(entry->d_name);
            if (new != NULL)
                file_insert_sorted(&list, new);
        }
    }
    closedir(dir);
    if (opts->t)
        file_sort_by_time(&list, path);
    if (opts->r)
        file_reverse_list(&list);
    file_print_list(list, path, opts);

    if (opts->R) {
        t_file *current = list;
        while (current != NULL) {
            // 1. Ignorer absolument "." et ".."
            if (my_strcmp(current->name, ".") != 0 && my_strcmp(current->name, "..") != 0) {
                
                char *new_path = build_path(path, current->name);
                struct stat st;
                
                // 2. Vérifier si c'est un dossier
                if (new_path != NULL && lstat(new_path, &st) != -1) {
                    if (S_ISDIR(st.st_mode)) {
                        my_putstr(1, "\n");
                        my_putstr(1, new_path);
                        my_putstr(1, ":\n");
                        
                        // 3. L'APPEL RÉCURSIF
                        my_ls(new_path, opts); 
                    }
                }
                if (new_path != NULL) {
                    free(new_path); // Libérer la mémoire
                }
            }
            current = current->next;
        }
    }

    file_free_list(list);
}

static void print_dirs(t_file *dirs, int has_files, int multiple,
    t_options *opts)
{
    t_file  *current;

    current = dirs;
    while (current != NULL)
    {
        if (current != dirs || has_files)
            my_putstr(1, "\n");
        if (multiple || opts->R)
        {
            my_putstr(1, current->name);
            my_putstr(1, ":\n");
        }
        my_ls(current->name, opts);
        current = current->next;
    }
}

static int  process_args(int argc, char **argv, t_options *opts)
{
    t_file  *files;
    t_file  *dirs;
    int     status;
    int     i;

    if (optind >= argc)
    {
        if (opts->d)
        {
            files = file_new(".");
            file_print_list(files, NULL, opts);
            file_free_list(files);
        }
        else
        {
            if (opts->R)
                my_putstr(1, ".:\n");
            my_ls(".", opts);
        }
        return (SUCCESS);
    }
    files = NULL;
    dirs = NULL;
    status = SUCCESS;
    i = optind;
    while (i < argc)
    {
            if (sort_arg(argv[i], &files, opts->d ? &files : &dirs) == -1)
            status = 2;
        i++;
    }
    if (opts->t)
    {
        file_sort_by_time(&files, NULL);
        file_sort_by_time(&dirs, NULL);
    }
    if (opts->r)
    {
        file_reverse_list(&files);
        file_reverse_list(&dirs);
    }
    if (opts->l)
        print_long_list(files, NULL, dirs);
    else
        file_print_list(files, NULL, opts);
    print_dirs(dirs, files != NULL, (argc - optind) > 1, opts);
    file_free_list(files);
    file_free_list(dirs);
    return (status);
}

int main(int argc, char *argv[])
{
    t_options   opts;

    if (parse_options(argc, argv, &opts) == -1)
        return (2);
    return (process_args(argc, argv, &opts));
}