// unnamed_0018CBE0.cpp -- playing a film. The name of the original file isn't known

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"

/*
================
func_0018CBE0

Plays a film and returns how it ended, as mpegmovie does. callback is asked in each round whether it goes on
================
*/
int func_0018CBE0(char *name, unsigned int volume, int width, int height, int (*callback)(int))
{
    int ret = 3;

    ret = func_001B7270(name, volume, width, height, callback);

    return ret;
}
