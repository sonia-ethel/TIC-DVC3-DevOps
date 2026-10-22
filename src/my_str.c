#include <unistd.h>
#include "my.h"
#include <stdlib.h>
#include <unistd.h>

size_t  my_strlen(const char *str)
{
    size_t  len;

    len = 0;
    while (str[len] != '\0')
        len++;
    return (len);
}

void    my_putstr(int fd, const char *str)
{
    write(fd, str, my_strlen(str));
}

void my_putchar(char c) {
    write(1, &c, 1);
}

void my_put_nbr(long nb) {
    if (nb < 0) {
        my_putchar('-');
        nb = -nb;
    }
    if (nb >= 10) {
        my_put_nbr(nb / 10);
    }
    my_putchar((nb % 10) + '0');
}

int     my_strcmp(const char *s1, const char *s2)
{
    size_t  i;

    i = 0;
    while (s1[i] != '\0' && s1[i] == s2[i])
        i++;
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

char    *my_strdup(const char *src)
{
    char    *copy;
    size_t  i;

    copy = malloc(my_strlen(src) + 1);
    if (copy == NULL)
        return (NULL);
    i = 0;
    while (src[i] != '\0')
    {
        copy[i] = src[i];
        i++;
    }
    copy[i] = '\0';
    return (copy);
}

char *build_path(const char *dir, const char *name)
{
    int len_dir = my_strlen(dir);
    int len_name = my_strlen(name);
    // +2 pour le '/' au milieu et le '\0' à la fin
    char *new_path = malloc(len_dir + len_name + 2); 
    
    if (new_path == NULL)
        return (NULL);

    int i = 0;
    while (dir[i] != '\0') {
        new_path[i] = dir[i];
        i++;
    }
    
    // Éviter de doubler le slash si le chemin de base est juste "/"
    if (dir[i - 1] != '/') {
        new_path[i] = '/';
        i++;
    }
    
    int j = 0;
    while (name[j] != '\0') {
        new_path[i + j] = name[j];
        j++;
    }
    new_path[i + j] = '\0';
    
    return (new_path);
}