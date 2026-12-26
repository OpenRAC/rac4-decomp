#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x10];
    s32 flags;
} WrenchDamageVars;
extern WrenchDamageVars *moby_get_damage_vars(void *);
extern void *coll_hit_moby[];

/* from rac3-decomp's func_L01_00337EF8 */
s32 wrench_hit_blocked(void) {
    WrenchDamageVars *p = moby_get_damage_vars(coll_hit_moby[0]);
    if (p != 0 && (p->flags & 2)) return 1;
    return 0;
}
