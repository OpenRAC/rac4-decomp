#include "common.h"
#include "names/pal/levels.h"

typedef struct MobyLink MobyLink;
struct MobyLink {
    u8 pad00[0x28];
    MobyLink *next;
    u8 pad2C[0x90];
    s16 oclass;
};

extern MobyLink *D_L01_00222E34;

/* Walks the moby list from D_00222E34 and returns the first moby of class 0x20ED, or 0. */
MobyLink *timed_kill_objective_find(void)
{
    MobyLink *moby;
    for (moby = D_L01_00222E34; moby != NULL; moby = moby->next) {
        if (moby->oclass == 0x20ED) {
            return moby;
        }
    }
    return NULL;
}
