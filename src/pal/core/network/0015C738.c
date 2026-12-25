#include "common.h"

typedef void (*Callback)();

extern Callback D_0021E028__pal;

/* Stores a callback pointer in D_0021E028__pal. */
void func_0015C738(Callback callback)
{
    D_0021E028__pal = callback;
}
