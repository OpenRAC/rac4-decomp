/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern u8 *moby_spawn_pal(s32, s32);
extern void moby_copy_placement(void *, void *);

/* Creates an object, optionally copies the source object, and enables it. */
u8 *moby_spawn_attached_child(void *source, s32 classId)
{
    u8 *object;
    u8 *result;

    object = moby_spawn_pal(classId, 128);
    result = 0;
    if (object) {
        if (*(u32 *)(object + 0x24))
            moby_copy_placement(object, source);
        *(object + 0x31) = 1;
        return object;
    }
    return result;
}
