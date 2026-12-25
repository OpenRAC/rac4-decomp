/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/L01_003F9760.c, with the US names. */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x46];
    u8 f46;
} Info;

typedef struct Target {
    u8 pad0[0x24];
    Info *f24;
    u8 pad28[0x90];
    struct Target *fB8;
} Target;

typedef struct {
    u32 f0;
    u8 pad4[0x58];
    Target *f5C;
} Link;

typedef struct {
    u8 pad0[0x30];
    Target *f30;
    Target *f34;
} State;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68[0x44];
    State *fAC;
} Self;

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
} Ctx;

extern s16 func_0054A7E0(u8 *a0, s32 a1);
extern s32 func_004765F0(void *);
extern void moby_set_state(void *, u8, s32);
extern s32 func_00415E88(void *);

/* Links self's state to target (or to target's parent when only the parent has a link), then
 * sets self->f67 when there is no target or func_00415E88 rejects it. */
void func_00416D80(Self *self, Ctx *ctx, Target *target)
{
    State *state = self->fAC;
    Link *link;

    if (target != 0 && self->f20 != 0x80 && func_0054A7E0(ctx->f26E4, 6) == 2) {
        link = (Link *)func_004765F0(target);
        if (link == 0 && target->fB8 != 0) {
            link = (Link *)func_004765F0(target->fB8);
            if (link != 0)
                target = target->fB8;
        }
        if (link != 0 && (link->f0 & 0x8000))
            link = 0;
        if (link != 0 || target->f24->f46 == 0xD) {
            if (link == 0) {
                state->f30 = target;
                state->f34 = 0;
            } else if (link->f5C == target) {
                state->f30 = target->fB8;
                state->f34 = target;
            } else {
                state->f30 = target;
                state->f34 = link->f5C;
            }
            moby_set_state(self, 0x20, -1);
        } else {
            self->f67 = 1;
        }
    }
    if (target == 0 || func_00415E88(target) == 0)
        self->f67 = 1;
}
