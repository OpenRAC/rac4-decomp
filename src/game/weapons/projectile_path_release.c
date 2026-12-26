#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct ProjectilePathSlot {
    char pad0[0x1C];
    s32 f1C;
} ProjectilePathSlot;

extern ProjectilePathSlot projectile_path_slots[];

/* Frees a projectile path slot; a negative index is ignored. */
void projectile_path_release(s32 i) {
    if (i >= 0) {
        ProjectilePathSlot *r = projectile_path_slots + i;
        r->f1C = 0;
    }
}
