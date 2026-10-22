#include <stdlib.h>
#include <dirent.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include "my.h"

#define SUCCESS 0
#define MINOR 1
#define SERIOUS 2

static int  my_ls(const char *path, t_ls *ls, t_visit *parent);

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

static int  max_status(int a, int b)
{
    if (a > b)
        return (a);
    return (b);
}

static void print_open_error(const char *path, int err)
{
    my_putstr(2, "my_ls: cannot open directory '");
    my_putstr(2, path);
    my_putstr(2, "': ");
    my_putstr(2, strerror(err));
    my_putstr(2, "\n");
}

static void print_loop_error(const char *path)
{
    my_putstr(2, "my_ls: ");
    my_putstr(2, path);
    my_putstr(2, ": not listing already-listed directory\n");
}

static int  is_visited(t_visit *visit, struct stat *st)
{
    while (visit != NULL)
    {
        if (visit->dev == st->st_dev && visit->ino == st->st_ino)
            return (1);
        visit = visit->parent;
    }
    return (0);
}

static int  open_dir(const char *path, DIR **dir, t_visit *self,
    t_visit *parent)
{
    struct stat st;

    *dir = opendir(path);
    if (*dir == NULL)
    {
        print_open_error(path, errno);
        if (parent == NULL)
            return (SERIOUS);
        return (MINOR);
    }
    self->parent = parent;
    self->dev = 0;
    self->ino = 0;
    if (stat(path, &st) == -1)
        return (SUCCESS);
    if (is_visited(parent, &st))
    {
        print_loop_error(path);
        closedir(*dir);
        *dir = NULL;
        return (SERIOUS);
    }
    self->dev = st.st_dev;
    self->ino = st.st_ino;
    return (SUCCESS);
}

static t_file   *read_dir(DIR *dir, t_options *opts)
{
    struct dirent   *entry;
    t_file          *list;
    t_file          *new;

    list = NULL;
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
    file_print_list(list, opts, path);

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

static void print_header(const char *path, t_ls *ls)
{
    if (ls->headers)
    {
        if (!ls->first)
            my_putstr(1, "\n");
        my_putstr(1, path);
        my_putstr(1, ":\n");
    }
    ls->first = 0;
}

static int  list_subdirs(const char *path, t_file *list, t_ls *ls,
    t_visit *self)
{
    char    *new_path;
    int     status;

    status = SUCCESS;
    while (list != NULL)
    {
        if (my_strcmp(list->name, ".") != 0 && my_strcmp(list->name, "..") != 0
            && list->stat_ok && S_ISDIR(list->st.st_mode))
        {
            new_path = build_path(path, list->name);
            if (new_path != NULL)
                status = max_status(status, my_ls(new_path, ls, self));
            free(new_path);
        }
        list = list->next;
    }
    return (status);
}

static int  my_ls(const char *path, t_ls *ls, t_visit *parent)
{
    DIR     *dir;
    t_file  *list;
    t_visit self;
    int     status;

    status = open_dir(path, &dir, &self, parent);
    if (dir == NULL)
        return (status);
    list = read_dir(dir, ls->opts);
    closedir(dir);
    print_header(path, ls);
    status = file_load_all(list, path, ls->opts);
    if (ls->opts->t)
        file_sort_by_time(&list);
    if (ls->opts->r)
        file_reverse_list(&list);
    file_print_list(list, path, ls->opts);
    if (ls->opts->R)
        status = max_status(status, list_subdirs(path, list, ls, &self));
    file_free_list(list);
    return (status);
}

static int  list_current_dir(t_ls *ls)
{
    t_file  *file;
    int     status;

    if (!ls->opts->d)
        return (my_ls(".", ls, NULL));
    file = file_new(".");
    if (file == NULL)
        return (SERIOUS);
    status = file_load_all(file, NULL, ls->opts);
    file_print_list(file, NULL, ls->opts);
    file_free_list(file);
    return (status);
}

static int  print_args(t_file **files, t_file **dirs, t_ls *ls)
{
    t_file  *current;
    int     status;

    if (ls->opts->t)
    {
        file_sort_by_time(files);
        file_sort_by_time(dirs);
    }
    if (ls->opts->r)
    {
        file_reverse_list(files);
        file_reverse_list(dirs);
    }
    if (ls->opts->l)
        print_long_list(*files, NULL, *dirs);
    else
        file_print_list(*files, NULL, ls->opts);
    if (*files != NULL)
        ls->first = 0;
    status = SUCCESS;
    current = *dirs;
    while (current != NULL)
    {
        status = max_status(status, my_ls(current->name, ls, NULL));
        current = current->next;
    }
    return (status);
}

static int  process_args(int argc, char **argv, t_ls *ls)
{
    t_file  *files;
    t_file  *dirs;
    int     status;
    int     i;

    ls->headers = ls->opts->R || (argc - optind) > 1;
    if (optind >= argc)
        return (list_current_dir(ls));
    files = NULL;
    dirs = NULL;
    status = SUCCESS;
    i = optind;
    while (i < argc)
    {
        if (sort_arg(argv[i], &files, ls->opts->d ? &files : &dirs,
            ls->opts) == -1)
            status = SERIOUS;
        i++;
    }
    file_print_list(files, opts, ".");    
    print_dirs(dirs, files != NULL, (argc - optind) > 1, opts);
    file_free_list(files);
    file_free_list(dirs);
    return (status);
}

int main(int argc, char *argv[])
{
    t_options   opts;
    t_ls        ls;

    if (parse_options(argc, argv, &opts) == -1)
        return (2);
    ls.opts = &opts;
    ls.first = 1;
    ls.headers = 0;
    return (process_args(argc, argv, &ls));
}
