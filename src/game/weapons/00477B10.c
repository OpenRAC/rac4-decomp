#include "common.h"
#include "names/game_data.h"
extern char *moby_array;
/* Remove an object index from the short list by replacing it with the last. */
void func_00477B10(void *p, short *a)
{
    int i;
    for (i = 1; i <= a[0]; i++)
        if (moby_array + a[i] * 256 == (char *)p) {
            a[i] = a[a[0]];
            a[0]--;
            return;
        }
}
