#include <stdio.h>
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
        if (entry->d_name[0] != '.')
            printf("%s\n", entry->d_name);
    }
    closedir(dir);
}

int main(int argc, char *argv[])
{
//    for (int i = 0; i != argc; i++) {
//        printf("%s\n", argv[i]);
//    }
    my_ls(argc > 1 ? argv[1] : ".");
    return SUCCESS;
}
