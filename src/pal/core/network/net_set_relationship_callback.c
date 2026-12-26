#include "common.h"
#include "names/pal/core.h"

typedef void (*Callback)();

extern Callback D_0021E028__pal;

/* Stores a callback pointer in D_0021E028__pal. */
void net_set_relationship_callback(Callback callback)
{
    D_0021E028__pal = callback;
}
