#include "common.h"
#include "names/game.h"

typedef struct JointModifier {
    u8 pad0[8];
    struct JointModifier *next;
} JointModifier;

typedef struct {
    u8 pad0[0x55];
    u8 f55;
    u8 pad1[6];
    JointModifier *joint_modifiers;
} Moby;

extern void fill_words(JointModifier *, s32, s32);

/* Unlinks a joint modifier from the moby's list, clears the moby's flag when the list empties,
   and zeroes the modifier. */
void moby_remove_joint_modifier(Moby *moby, JointModifier *modifier)
{
    JointModifier *previous;

    if (modifier == 0) {
        return;
    }
    if (moby->joint_modifiers == modifier) {
        moby->joint_modifiers = modifier->next;
    } else {
        if (moby->joint_modifiers == 0) {
            goto empty;
        }
        previous = moby->joint_modifiers;
        while (previous->next != 0 && previous->next != modifier) {
            previous = previous->next;
        }
        if (previous->next == modifier) {
            previous->next = modifier->next;
        }
    }
    if (moby->joint_modifiers != 0) {
        goto call;
    }
empty:
    moby->f55 &= 0x7F;
call:
    fill_words(modifier, 0, 0x40);
}
