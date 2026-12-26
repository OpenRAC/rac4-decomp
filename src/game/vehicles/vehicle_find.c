#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

int vehicle_count = 0;
typedef struct Type1 {
    int id;
    char p[0x33C];
} Type1;
extern Type1 vehicle_list[];
/* Find the first table entry with the requested identifier. */
void *vehicle_find(int a)
{
    int i;
    for (i = 0; i < vehicle_count; i++) {
        Type1 *p = vehicle_list + i;
        if (p->id == a)
            return p;
    }
    return 0;
}
