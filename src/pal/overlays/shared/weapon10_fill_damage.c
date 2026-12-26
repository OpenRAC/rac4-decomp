/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0xC0];
    vu0_q fC0;
} Source;

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
    u8 pad26E8[0x2EF0 - 0x26E8];
    Source *f2EF0;
    u8 pad2EF4[0x2FB0 - 0x2EF4];
    f32 f2FB0;
} Ctx;

typedef struct {
    u8 pad0[0x34];
    Ctx *ctx;
} Owner;

typedef struct {
    u8 pad0[0xAC];
    Owner *fAC;
    u8 padB0[0xBC - 0xB0];
    u16 fBC;
} Actor;

typedef struct {
    vu0_q f0;
    Actor *f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24;
    s32 f28;
} Effect;

extern void *func_0054A290__pal(s32 item, s32 variant);
extern f32 weapon_get_level_value(s32 inventory, s32 slot, s32 mode, s32 scale);
extern s16 weapon_get_omega_mod(u8 *inventory, s32 slot);

/* Fill an effect record from the actor and a vector with its own W, and set its
 * flags from the owner's slot-10 inventory entries. */
void weapon10_fill_damage(Actor *actor, Effect *out, vu0_q vector)
{
    Owner *owner = actor->fAC;

    out->f14 = 0x800;
    out->f10 = actor;
    out->f1C = weapon_get_level_value((s32)owner->ctx->f26E4, 10, 0, 1);
    out->f0 = vector;
    out->f0 = vu0_set_w(vector, vu0_w_bits(0x45AFDF66));
    out->f20 = 1;
    out->f18 = 3;
    out->f19 = ((u8 *)func_0054A290__pal(5, 0))[0x2F];
    out->f1A = actor->fBC;
    if (weapon_get_omega_mod(owner->ctx->f26E4, 10) == 3)
        out->f14 |= 0x800000;
    if (weapon_get_omega_mod(owner->ctx->f26E4, 10) == 7)
        out->f14 |= 0x80;
    if (weapon_get_omega_mod(owner->ctx->f26E4, 10) == 8)
        out->f14 |= 0x40;
    if (weapon_get_omega_mod(owner->ctx->f26E4, 10) == 6)
        out->f14 |= 0x100;
    if (weapon_get_omega_mod(owner->ctx->f26E4, 10) == 5)
        out->f14 |= 0x400;
}
