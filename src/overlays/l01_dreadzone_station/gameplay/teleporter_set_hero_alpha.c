/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
} Target;

typedef struct {
    u8 pad00[0x22F0];
    Target *first;
    Target *second;
} Slot;

typedef struct {
    u8 pad00[0x2EF0];
    Target *body;
} Owner;

typedef struct {
    u8 value;
} Alpha;

/* Keeps the alpha of one object between 12 and 127. */
static __inline__ void clamp_alpha(Target *target) {
    Alpha alpha;
    u32 before;

    alpha.value = target->alpha;
    before = alpha.value;
    if (before > 127) {
        alpha.value = 127;
    }
    if (alpha.value < 12) {
        alpha.value = 12;
    }
    target->alpha = alpha.value;
}

/* Sets the alpha of the owner's body and of what hangs in five of its six slots (not the fourth) from the share, 12 to 127. */
void teleporter_set_hero_alpha(Owner *owner, f32 share) {
    s32 i;

    owner->body->alpha = (s32)(share * 115.0f) + 12;
    clamp_alpha(owner->body);
    for (i = 0; i < 6; i++) {
        Slot *slot = (Slot *)((u8 *)owner + i * 0x50);

        if (i == 3) {
            continue;
        }
        if (slot->first != 0) {
            slot->first->alpha = (s32)(share * 115.0f) + 12;
            clamp_alpha(slot->first);
        }
        if (slot->second != 0) {
            slot->second->alpha = (s32)(share * 115.0f) + 12;
            clamp_alpha(slot->second);
        }
    }
}
