#include "common.h"
#include "names/level_01.h"

int vehicle_state_count = 0;
typedef struct Type1 {
    int f0;
    char pad[0x2AC];
    int f2B0;
    char tail[0x8C];
} Type1;
extern Type1 vehicle_state_pool[];
/* Find the first table entry with the requested identifier. */
void *func_L01_006AE9A0(int a)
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
void *func_L01_006AE9E8(int a)
{
    int i;
    for (i = 0; i < vehicle_state_count; i++) {
        Type1 *p = vehicle_state_pool + i;
        if (p->f2B0 == a)
            return p;
    }
    return 0;
}
