#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 b[4];
} Type0;

typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[3];
} TypeSub;

typedef struct {
    TypeSub f0[64];
    u8 f300;
    u8 pad301[3];
} TypeElem;

extern void challenge_level_update_flags(s32);
extern Type0 D_0021F1B8[];
extern TypeElem D_1F87F0[];

s32 new_level_mask = 0;
s32 D_0021F1AC = 0;

/* Updates the flags of levels 1 to 15 and records in two masks which levels, and which of four
   tracked challenges of level 1, became unlocked. */
void challenge_progress_refresh(void) {
    Type0 tracked = D_0021F1B8[0];
    s32 old_mask = 0;
    s32 i, level, k;

    for (i = 0; i < 4; i++) {
        TypeSub *sub = &D_1F87F0[0].f0[tracked.b[i]];
        s32 v = sub->f8;
        if ((v >> 1) & 1) {
            old_mask |= 1 << i;
        }
    }
    new_level_mask = 0;
    for (level = 1; level < 16; level++) {
        TypeElem *e = &D_1F87F0[(level - 1) % 20];
        s32 v1 = e->f300;
        s32 was_unlocked = (v1 >> 1) & 1;
        challenge_level_update_flags(level);
        if (!was_unlocked) {
            s32 v2 = e->f300;
            if ((v2 >> 1) & 1) {
                new_level_mask |= 1 << level;
            }
        }
    }
    challenge_level_update_flags(1);
    D_0021F1AC = 0;
    for (k = 0; k < 4; k++) {
        if ((((old_mask >> k) ^ 1) & 1)) {
            TypeSub *sub = &D_1F87F0[0].f0[tracked.b[k]];
            s32 v = sub->f8;
            if ((v >> 1) & 1) {
                D_0021F1AC |= 1 << k;
            }
        }
    }
}
