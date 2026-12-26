#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"
typedef struct Object Object;
typedef struct {
    s32 f0;
    s32 (*f4)(Object *);
} ClassHookEntry;
struct Object {
    char pad[0x20];
    u8 type;
    char pad21[0x9B];
    s16 index;
};
typedef struct {
    s32 f0;
    u32 flags;
} Flags;
extern Flags *moby_get_motion_vars(Object *);
/* Returns 1 for a null or deleted moby, one whose class hook of kind 14 accepts it, or one with
   flag 0x100 in its pvar block; else 0. */
s32 moby_is_dead_or_excluded(Object *moby)
{
    ClassHookEntry *e;
    Flags *f;
    if (!moby || moby->type == 254 || moby->type == 253)
        return 1;
    e = class_vtable_get(moby->index, 14, 28);
    if (e && e->f4 && e->f4(moby))
        return 1;
    f = moby_get_motion_vars(moby);
    if (f && (f->flags & 0x100))
        return 1;
    return 0;
}
