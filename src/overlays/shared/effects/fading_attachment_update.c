#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 D_002202CC;
extern s32 current_level;
extern f32 D_00222B8C;
extern void moby_follow_parent_joint(void *, s32);
extern s32 moby_debris_update(void *);
extern s32 rand_below(s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_delete(void *);

/* Keeps an object on its parent's joint; once it is off screen or a random chance hits, it fades
   its alpha by 2 a frame and then removes itself. */
void fading_attachment_update(void *arg0) {
    u8 *o = arg0;
    u8 *p;
    if (D_002202CC != 0) {
        moby_follow_parent_joint(o, D_002202CC);
    }
    p = *(u8 **)(o + 0xB8);
    if (p != 0) {
        u8 k = p[0x20];
        if (k == 0xFE) {
            *(u8 **)(o + 0xB8) = 0;
        } else if (k == 0xFD) {
            *(u8 **)(o + 0xB8) = 0;
        } else if (p[0x30] < o[0x30]) {
            *(u8 **)(o + 0xB8) = 0;
        }
    }
    switch (o[0x20]) {
    case 0:
        moby_debris_update(o);
        if ((u32)(current_level - 0x256B) >= 2) {
            if (moby_debris_update(o) != 0 || (D_00222B8C > 0.95f && rand_below(10) == 0)) {
                moby_set_state(o, 1, -1);
                *(u16 *)(o + 0x34) |= 0x2800;
            }
        }
        break;
    case 1:
        moby_debris_update(o);
        if (o[0x23] < 2) {
            moby_delete(o);
        } else {
            o[0x23] -= 2;
        }
        break;
    }
}
