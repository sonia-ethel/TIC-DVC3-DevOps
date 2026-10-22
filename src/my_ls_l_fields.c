#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#include "my.h"

#define SIX_MONTHS 15778476

size_t  nbr_len(unsigned long nb)
{
    size_t  len;

    len = 1;
    while (nb >= 10)
    {
        nb = nb / 10;
        len++;
    }
    return (len);
}

void    put_padding(size_t len, size_t width)
{
    while (len < width)
    {
        my_putstr(1, " ");
        len++;
    }
}

static char perm_char(int is_set, int is_special, char c, char special)
{
    if (is_special && is_set)
        return (special);
    if (is_special)
        return (special - 32);
    if (is_set)
        return (c);
    return ('-');
}

static char file_type(mode_t mode)
{
    if (S_ISDIR(mode))
        return ('d');
    if (S_ISLNK(mode))
        return ('l');
    if (S_ISCHR(mode))
        return ('c');
    if (S_ISBLK(mode))
        return ('b');
    if (S_ISFIFO(mode))
        return ('p');
    if (S_ISSOCK(mode))
        return ('s');
    return ('-');
}

void    print_mode(mode_t mode)
{
    char    str[11];

    str[0] = file_type(mode);
    str[1] = perm_char(mode & S_IRUSR, 0, 'r', 0);
    str[2] = perm_char(mode & S_IWUSR, 0, 'w', 0);
    str[3] = perm_char(mode & S_IXUSR, mode & S_ISUID, 'x', 's');
    str[4] = perm_char(mode & S_IRGRP, 0, 'r', 0);
    str[5] = perm_char(mode & S_IWGRP, 0, 'w', 0);
    str[6] = perm_char(mode & S_IXGRP, mode & S_ISGID, 'x', 's');
    str[7] = perm_char(mode & S_IROTH, 0, 'r', 0);
    str[8] = perm_char(mode & S_IWOTH, 0, 'w', 0);
    str[9] = perm_char(mode & S_IXOTH, mode & S_ISVTX, 'x', 't');
    str[10] = '\0';
    my_putstr(1, str);
}

void    print_mode_unknown(mode_t mode)
{
    char    type[2];

    type[0] = file_type(mode);
    type[1] = '\0';
    my_putstr(1, type);
    my_putstr(1, "?????????");
}

void    print_date(time_t mtime, time_t now)
{
    char    *str;

    str = ctime(&mtime);
    if (str == NULL)
        return ;
    write(1, str + 4, 7);
    if (mtime > now - SIX_MONTHS && mtime <= now)
        write(1, str + 11, 5);
    else
    {
        write(1, " ", 1);
        write(1, str + 20, 4);
    }
}
