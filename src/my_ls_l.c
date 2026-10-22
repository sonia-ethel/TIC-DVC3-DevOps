#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <stdlib.h>
#include <unistd.h>
#include "my.h"

static const char   *owner_name(struct stat *st)
{
    struct passwd   *pwd;

    pwd = getpwuid(st->st_uid);
    if (pwd == NULL)
        return (NULL);
    return (pwd->pw_name);
}

static const char   *group_name(struct stat *st)
{
    struct group    *grp;

    grp = getgrgid(st->st_gid);
    if (grp == NULL)
        return (NULL);
    return (grp->gr_name);
}

static size_t   id_len(const char *name, unsigned long id)
{
    if (name != NULL)
        return (my_strlen(name));
    return (nbr_len(id));
}

static void print_id(const char *name, unsigned long id, size_t width)
{
    if (name != NULL)
        my_putstr(1, name);
    else
        my_put_nbr(id);
    put_padding(id_len(name, id), width);
}

static unsigned long    dev_major(dev_t dev)
{
    return (((dev >> 8) & 0xfff) | ((unsigned int)(dev >> 32) & ~0xfffu));
}

static unsigned long    dev_minor(dev_t dev)
{
    return ((dev & 0xff) | ((unsigned int)(dev >> 12) & ~0xffu));
}

static void update_max(size_t *max, size_t len)
{
    if (len > *max)
        *max = len;
}

static void init_widths(t_widths *w)
{
    w->links = 0;
    w->owner = 0;
    w->group = 0;
    w->size = 0;
    w->major = 0;
    w->minor = 0;
}

static void compute_widths(t_file *list, t_widths *w)
{
    while (list != NULL)
    {
        if (!list->stat_ok)
        {
            update_max(&w->links, 1);
            update_max(&w->owner, 1);
            update_max(&w->group, 1);
            update_max(&w->size, 1);
            list = list->next;
            continue ;
        }
        update_max(&w->links, nbr_len(list->st.st_nlink));
        update_max(&w->owner, id_len(owner_name(&list->st), list->st.st_uid));
        update_max(&w->group, id_len(group_name(&list->st), list->st.st_gid));
        if (S_ISCHR(list->st.st_mode) || S_ISBLK(list->st.st_mode))
        {
            update_max(&w->major, nbr_len(dev_major(list->st.st_rdev)));
            update_max(&w->minor, nbr_len(dev_minor(list->st.st_rdev)));
        }
        else
            update_max(&w->size, nbr_len(list->st.st_size));
        list = list->next;
    }
}

static void print_size(struct stat *st, t_widths *w)
{
    unsigned long   major;
    unsigned long   minor;

    if (S_ISCHR(st->st_mode) || S_ISBLK(st->st_mode))
    {
        major = dev_major(st->st_rdev);
        minor = dev_minor(st->st_rdev);
        put_padding(nbr_len(major) + 2 + w->minor, w->size);
        my_put_nbr(major);
        my_putstr(1, ", ");
        put_padding(nbr_len(minor), w->minor);
        my_put_nbr(minor);
        return ;
    }
    put_padding(nbr_len(st->st_size), w->size);
    my_put_nbr(st->st_size);
}

static void print_link_target(t_file *file, const char *dir)
{
    char    target[4096];
    char    *path;
    ssize_t len;

    if (dir == NULL)
        len = readlink(file->name, target, sizeof(target) - 1);
    else
    {
        path = build_path(dir, file->name);
        if (path == NULL)
            return ;
        len = readlink(path, target, sizeof(target) - 1);
        free(path);
    }
    if (len == -1)
        return ;
    target[len] = '\0';
    my_putstr(1, " -> ");
    my_putstr(1, target);
}

static void print_long_line(t_file *file, const char *dir, t_widths *w,
    time_t now)
{
    print_mode(file->st.st_mode);
    my_putstr(1, " ");
    put_padding(nbr_len(file->st.st_nlink), w->links);
    my_put_nbr(file->st.st_nlink);
    my_putstr(1, " ");
    print_id(owner_name(&file->st), file->st.st_uid, w->owner);
    my_putstr(1, " ");
    print_id(group_name(&file->st), file->st.st_gid, w->group);
    my_putstr(1, " ");
    print_size(&file->st, w);
    my_putstr(1, " ");
    print_date(file->st.st_mtime, now);
    my_putstr(1, " ");
    my_putstr(1, file->name);
    if (S_ISLNK(file->st.st_mode))
        print_link_target(file, dir);
    my_putstr(1, "\n");
}

static void print_unknown_line(t_file *file, t_widths *w)
{
    print_mode_unknown(file->st.st_mode);
    my_putstr(1, " ");
    put_padding(1, w->links);
    my_putstr(1, "? ?");
    put_padding(1, w->owner);
    my_putstr(1, " ?");
    put_padding(1, w->group);
    my_putstr(1, " ");
    put_padding(1, w->size);
    my_putstr(1, "? ");
    put_padding(1, 12);
    my_putstr(1, "? ");
    my_putstr(1, file->name);
    my_putstr(1, "\n");
}

static void print_total(t_file *list)
{
    unsigned long   blocks;

    blocks = 0;
    while (list != NULL)
    {
        if (list->stat_ok)
            blocks += list->st.st_blocks;
        list = list->next;
    }
    my_putstr(1, "total ");
    my_put_nbr((blocks + 1) / 2);
    my_putstr(1, "\n");
}

void    print_long_list(t_file *list, const char *dir, t_file *others)
{
    t_file      *current;
    t_widths    w;
    struct stat now;

    if (stat("/proc/self", &now) == -1)
        now.st_mtime = 0;
    init_widths(&w);
    compute_widths(list, &w);
    compute_widths(others, &w);
    if (w.major > 0)
        update_max(&w.size, w.major + 2 + w.minor);
    if (dir != NULL)
        print_total(list);
    current = list;
    while (current != NULL)
    {
        if (current->stat_ok)
            print_long_line(current, dir, &w, now.st_mtime);
        else
            print_unknown_line(current, &w);
        current = current->next;
    }
}
