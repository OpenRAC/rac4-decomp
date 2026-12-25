#include "overlay_table_00358FA0.h"
#include "names/level_00.h"

/* Find the first table entry with the requested identifier. */
void *func_L00_006F0C48(int a)
{
    int i;
    for (i = 0; i < vehicle_count; i++) {
        ActorEntry *p = vehicle_list + i;
        if (p->id == a)
            return p;
    }
    return 0;
}
