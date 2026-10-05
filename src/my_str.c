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