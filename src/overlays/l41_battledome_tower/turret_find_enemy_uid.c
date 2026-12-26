/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct TurretVars {
    u8 pad0[0x200];
    s32 target_uid;
    u8 pad204[0x18];
    s32 team;
} TurretVars;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    TurretVars *pvars;
} Moby;

extern s32 null_guber_uid;
extern s32 turret_find_nearest_enemy(Moby *obj, vu0_q *pos);
extern u32 moby_guber_uid(s32 arg0);

// Raises a copy of the object position by 0.5 in z and, when fAC->f200 is `null_guber_uid` or force is set, looks
// it up with `turret_find_nearest_enemy`; returns `moby_guber_uid` of a hit, else `null_guber_uid` (also when fAC->f21C is -2).
s32 turret_find_enemy_uid(Moby *obj, s32 force)
{
    TurretVars *sub = obj->pvars;
    s32 id = sub->target_uid;
    vu0_q half;
    vu0_q pos;
    s32 found;

    if (sub->team == -2) {
        return null_guber_uid;
    }
    pos = obj->position;
    __asm__("qmtc2 %1, %0" : "=j"(half) : "r"(0x3F000000)); /* 0.5f */
    __asm__("vaddx.z %0, %1, %2x" : "=j"(pos) : "0"(pos), "j"(half));
    if (id == null_guber_uid || force != 0) {
        found = turret_find_nearest_enemy(obj, &pos);
        if (found != 0) {
            return moby_guber_uid(found);
        }
    }
    return null_guber_uid;
}
