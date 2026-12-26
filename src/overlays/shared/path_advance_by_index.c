#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"

extern unsigned int level_splines[];
extern int path_advance_point(char *object, char *entry, float base);

/* from rac2-decomp's func_L09_0033E690 */
int path_advance_by_index(char *object, int index, float base)
{
    unsigned int entry;
    if (index == -1)
        return -1;
    entry = level_splines[index];
    if (entry == 0)
        return -1;
    return path_advance_point(object, (char *)entry, base);
}
