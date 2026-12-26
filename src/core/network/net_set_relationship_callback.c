#include "common.h"
#include "names/core.h"

typedef void (*Callback)();

extern Callback D_0021DFA0;

/* Stores a callback pointer in D_0021DFA0. */
void net_set_relationship_callback(Callback callback)
{
    D_0021DFA0 = callback;
}
