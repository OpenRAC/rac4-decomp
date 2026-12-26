#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

int vehicle_state_count = 0;
typedef struct Type1 {
    int f0;
    char pad[0x2AC];
    int f2B0;
    char tail[0x8C];
} Type1;
extern Type1 vehicle_state_pool[];
/* Find the first table entry with the requested identifier. */
void *vehicle_find_by_id(int a)
{
    int i;
    for (i = 0; i < vehicle_state_count; i++) {
        Type1 *p = vehicle_state_pool + i;
        if (p->f0 == a)
            return p;
    }
    return 0;
}

/* Looks up the identifier in the second field of each entry. */
void *vehicle_find_by_moby(int a)
{
    int i;
    for (i = 0; i < vehicle_state_count; i++) {
        Type1 *p = vehicle_state_pool + i;
        if (p->f2B0 == a)
            return p;
    }
    return 0;
}
