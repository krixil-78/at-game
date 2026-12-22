#include "clamping.h"

int clamp(int v, int min, int max)
{
    return (v < min) ? min : (v > max) ? max : v ;
}