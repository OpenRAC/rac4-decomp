/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/mine_attach_to_target.c, with the US names. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Info;

typedef struct AttachTargetMoby {
    u8 pad0[0x24];
    Info *f24;
    u8 pad28[0x90];
    struct AttachTargetMoby *parent;
} AttachTargetMoby;

typedef struct {
    u32 f0;
    u8 pad4[0x58];
    AttachTargetMoby *f5C;
} Link;

typedef struct {
    u8 pad0[0x30];
    AttachTargetMoby *attached_moby;
    AttachTargetMoby *f34;
} MineAttachVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68[0x44];
    MineAttachVars *pvars;
} MineMoby;

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
} Ctx;

extern s16 weapon_get_omega_mod(u8 *a0, s32 a1);
extern s32 moby_get_motion_vars(void *);
extern void moby_set_state(void *, u8, s32);
extern s32 mine_ignores_moby(void *);

/* Links self's state to target (or to target's parent when only the parent has a link), then
 * sets self->f67 when there is no target or `mine_ignores_moby` rejects it. */
void mine_attach_to_target(MineMoby *self, Ctx *ctx, AttachTargetMoby *target)
{
    MineAttachVars *state = self->pvars;
    Link *link;

    if (target != 0 && self->state != 0x80 && weapon_get_omega_mod(ctx->f26E4, 6) == 2) {
        link = (Link *)moby_get_motion_vars(target);
        if (link == 0 && target->parent != 0) {
            link = (Link *)moby_get_motion_vars(target->parent);
            if (link != 0)
                target = target->parent;
        }
        if (link != 0 && (link->f0 & 0x8000))
            link = 0;
        if (link != 0 || target->f24->f46 == 0xD) {
            if (link == 0) {
                state->attached_moby = target;
                state->f34 = 0;
            } else if (link->f5C == target) {
                state->attached_moby = target->parent;
                state->f34 = target;
            } else {
                state->attached_moby = target;
                state->f34 = link->f5C;
            }
            moby_set_state(self, 0x20, -1);
        } else {
            self->f67 = 1;
        }
    }
    if (target == 0 || mine_ignores_moby(target) == 0)
        self->f67 = 1;
}
