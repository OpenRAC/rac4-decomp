#include "overlay_table_00358FA0.h"
#include "names/level_00.h"
#include "names/levels.h"

/* Find the first table entry with the requested identifier. */
void *vehicle_find_mp_menu(int a)
{
    int i;
    for (i = 0; i < vehicle_count; i++) {
        ActorEntry *p = vehicle_list + i;
        if (p->id == a)
            return p;
    }
    return 0;
}
