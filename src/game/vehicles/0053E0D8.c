#include "common.h"
#include "names/game_data.h"

int vehicle_count = 0;
typedef struct Type1 {
    int f0;
    char p[0x33C];
} Type1;
extern Type1 vehicle_list[];
/* Find the first table entry with the requested identifier. */
void *func_0053E0D8(int a)
{
    int i;
    for (i = 0; i < vehicle_count; i++) {
        Type1 *p = vehicle_list + i;
        if (p->f0 == a)
            return p;
    }
    return 0;
}
