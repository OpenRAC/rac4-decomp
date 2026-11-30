#include "overlay_table_00358FA0.h"

int D_002206C4 = 0;
/* Find the first table entry with the requested identifier. */
void *func_L00_006F0C48(int a)
{
    int i;
    for (i = 0; i < D_002206C4; i++) {
        ActorEntry *p = D_00358FA0 + i;
        if (p->id == a)
            return p;
    }
    return 0;
}
