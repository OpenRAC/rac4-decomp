#include "common.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x120];
    vu0_q velocity;
} Anim;

typedef struct {
    u8 pad0[0x20];
    u8 kind;
} Moby;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    f32 f1C;
} Hit;

extern Anim *moby_get_motion_vars(Moby *);
extern void bone_effect_emit_pieces(Moby *, Hit *, vu0_q *, s32, s32, s32);

/* Throws the pieces of a hit object, 1 to 12 of them by the strength of the hit, along with its own movement. Only kind 2 sets
 * the colour, and nothing ever sets glow: both are read before they are set, as on the disc ($17, $20). */
void bone_effect_throw_hit_pieces(Moby *moby, Hit *hit) {
    vu0_q velocity;
    Anim *anim;
    s32 colour;
    s32 glow;
    s32 count;

    switch (moby->kind) {
    case 2:
        colour = 0x804020;
        break;
    case 3:
        break;
    default:
        return;
    }
    if (glow || colour) {
        count = (s32)(hit->f18 * hit->f1C * 3.0f);
        if (count > 12) {
            count = 12;
        }
        if (count < 1) {
            count = 1;
        }
        anim = moby_get_motion_vars(moby);
        if (anim != 0) {
            velocity = anim->velocity;
        } else {
            qzero_r(&velocity);
        }
        bone_effect_emit_pieces(moby, hit, &velocity, count, glow, colour);
    }
}
