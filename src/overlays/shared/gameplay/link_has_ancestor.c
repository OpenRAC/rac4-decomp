#include "common.h"
#include "names/levels.h"
typedef struct Link {
    u8 unused[0x1C];
    const struct Link *parent;
} Link;
/* Returns 1 when target is found along the parent chain of object, or when there is no target; 0
   when object is null or is the target itself. */
s32 link_has_ancestor(const Link *object, const Link *target)
{
    if (!target)
        return 1;
    if (!object || object == target)
        return 0;
    while (object) {
        if (object == target)
            return 1;
        object = object->parent;
    }
    return 0;
}
