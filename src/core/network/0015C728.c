#include "common.h"

typedef void (*Callback)();

extern Callback D_0021DFA0;

/* Stores a callback pointer in D_0021DFA0. */
void func_0015C728(Callback callback)
{
    D_0021DFA0 = callback;
}
