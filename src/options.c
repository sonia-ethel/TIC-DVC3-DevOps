#include <unistd.h>
#include "my.h"

static void init_options(t_options *opts)
{
    opts->l = 0;
    opts->R = 0;
    opts->r = 0;
    opts->d = 0;
    opts->t = 0;
    opts->a = 0;
    opts->A = 0;
    opts->L = 0;
}

static void set_option(t_options *opts, int c)
{
    if (c == 'l')
        opts->l = 1;
    else if (c == 'R')
        opts->R = 1;
    else if (c == 'r')
        opts->r = 1;
    else if (c == 'd')
        opts->d = 1;
    else if (c == 't')
        opts->t = 1;
    else if (c == 'a')
    {
        opts->a = 1;
        opts->A = 0;
    }
    else if (c == 'A')
    {
        opts->A = 1;
        opts->a = 0;
    }
    else if (c == 'L')
        opts->L = 1;
}

int     parse_options(int argc, char **argv, t_options *opts)
{
    int c;

    init_options(opts);
    c = getopt(argc, argv, "lRrdtaAL");
    while (c != -1)
    {
        if (c == '?')
            return (-1);
        set_option(opts, c);
        c = getopt(argc, argv, "lRrdtaAL");
    }
    return (0);
}