#include "common.h"
#include "names/game.h"

extern void *moby_get_damage_vars(void *);

/* Return field 0x2C of the object, or zero when there is none. */
s16 moby_get_target_flags(void *object) {
    void *temp_v0;

    temp_v0 = moby_get_damage_vars(object);
    return temp_v0 != NULL ? *(s16 *)((u8 *)temp_v0 + 0x2C) : 0;
}
