/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct MobyDamageVars {
    char _p0[0x74];
    s32 radius;
} MobyDamageVars;
typedef struct TargetingVars {
    vu0_q position;
    vu0_q *target;
    u16 target_flags;
    u16 f16;
    u16 f18;
    char _p1A[2];
    u16 flags;
    u16 kind;
    char _p20[0x1D];
    u8 target_slot;
    char _p3E[0x12];
    void *targets[8];
    s32 f70[8];
} TargetingVars;

extern TargetingVars *moby_pvar_header_word0c(Moby *);
extern s16 moby_get_target_flags(void *);
extern MobyDamageVars *moby_get_damage_vars(void *);
extern void target_record_clear(Moby *);
extern void moby_register_as_attacker(Moby *);
extern vu0_q moby_random_volume_point(void *, s32);

/* v with 1 in its w lane. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

// Fastens a moby to another one: finds or takes the target's slot in the contact's list, stores the target and the kind, and places the contact at the target.
void moby_force_target(Moby *moby, void *target, s32 kind) {
    if (target != 0) {
        TargetingVars *contact = moby_pvar_header_word0c(moby);

        if (contact != 0) {
            s32 slot;
            s32 i;

            target_record_clear(moby);
            slot = 0;
            for (i = 0; i < 8; i++) {
                if (contact->targets[i] == target) {
                    slot = i;
                    break;
                }
                if (contact->targets[i] == 0) {
                    slot = i;
                }
            }
            if (contact->targets[slot] != target) {
                contact->targets[slot] = target;
                contact->f70[slot] = 0;
            }
            contact->target = contact->targets[slot];
            contact->f16 = 1;
            contact->f18 = 0;
            contact->target_flags = moby_get_target_flags(contact->target);
            contact->kind = kind;
            contact->target_slot = slot;
            moby_register_as_attacker(moby);
            if (contact->flags & 0x80) {
                contact->position = vu0_scale_xyz(*contact->target, vu0_const_x(0x3A800000));
                contact->position = set_w1(contact->position);
            } else {
                contact->position = moby_random_volume_point(contact->target, moby_get_damage_vars(contact->target)->radius);
            }
        }
    }
}
