#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char *moby_array;
/* Append the object index when absent and space remains. */
void moby_index_list_add(void *p, short *a, short n)
{
    short k = ((int)p - (int)moby_array) >> 8;
    int i;
    for (i = 1; i <= a[0]; i++)
        if (a[i] == k)
            return;
    if (a[0] < n) {
        a[0]++;
        a[a[0]] = k;
    }
}
