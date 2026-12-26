#include "common.h"
#include "names/levels.h"

typedef struct MountedGunMoby MountedGunMoby;
struct MountedGunMoby {
    char _p0[0xAC];
    s32 vars;
};
/* Return an observed field or field-derived value through the documented pointer offsets. */

/* Returns the address at offset 0x108 of the moby's pvars. */
s32 mounted_gun_get_spawn_record(MountedGunMoby *moby) {
    return moby->vars + 0x108;
}
