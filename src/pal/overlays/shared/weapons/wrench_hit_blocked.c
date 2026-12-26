#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x10];
    u32 flags;
} Obj_461220;
extern Obj_461220 *moby_get_damage_vars_pal(s32);
extern s32 D_00242458[];

/* PAL: from rac3-decomp's func_L01_00337EF8 */
s32 wrench_hit_blocked(void) {
    Obj_461220 *p = moby_get_damage_vars_pal(D_00242458[0]);
    if (p != 0 && (p->flags & 2)) return 1;
    return 0;
}
