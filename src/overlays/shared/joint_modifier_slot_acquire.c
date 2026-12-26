#include "common.h"
#include "vu0.h"

#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s8 b0;
    s8 b1;
    s8 b2;
    s8 b3;
    s32 f4;
    s32 f8;
    s32 fC;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
    u8 *owner;
    u8 pad44[0xC];
} JointModifier;

extern JointModifier joint_modifier_slots[];
extern void moby_add_joint_modifier(u8 *, s32, u8 *);

/* Takes the first free slot of the 64, resets it and binds it to the object's point. */
s32 joint_modifier_slot_acquire(u8 *owner, s32 point)
{
    JointModifier *slot;
    s32 i;
    vu0_q pair;
    vu0_q one;

    for (i = 0; i < 64; i++) {
        slot = &joint_modifier_slots[i];
        if (slot->owner == 0) {
            pair = vu0_pair_const_q(0, 0);
            one = pcpyld_asm(pair, pair);
            slot->f4 = -1;
            slot->owner = owner;
            slot->b3 = 0;
            slot->b0 = 0;
            slot->fC = 0;
            slot->f8 = 0;
            qzero_r(&slot->f10);
            slot->f30 = one;
            slot->f20 = one;
            slot->b2 = 0;
            slot->b1 = 0;
            moby_add_joint_modifier(owner, point, (u8 *)slot);
            goto out;
        }
    }
out:
    return i;
}
