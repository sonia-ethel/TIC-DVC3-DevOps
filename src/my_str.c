#include <unistd.h>
#include "my.h"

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

int     my_strcmp(const char *s1, const char *s2)
{
    size_t  i;

    i = 0;
    while (s1[i] != '\0' && s1[i] == s2[i])
        i++;
    return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

