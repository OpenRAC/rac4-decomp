#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005F1180(void *, void *);

/* Look up an object by id, link it to the given one and mark it. */
u8 *moby_spawn_attached_child(void *link_source, s32 object_id) {
    u8 *p = func_L00_005DD000(object_id, 0x80);
    if (p) {
        if (*(s32 *)(p + 0x24)) {
            func_L00_005F1180(p, link_source);
        }
        p[0x31] = 1;
        return p;
    }
    return 0;
}
