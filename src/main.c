#include "my.h"
#include <dirent.h>

#define SUCCESS 0
#define FAIL 1

static void my_ls(const char *path)
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir(path);
    if (!dir)
        return;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] != '.') {
            my_putstr(1, entry->d_name);
            my_putstr(1, "\n");
        }
    }
    closedir(dir);
}

int main(int argc, char *argv[])
{

    my_ls(argc > 1 ? argv[1] : ".");
    return SUCCESS;
}
