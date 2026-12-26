/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 base_scale;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    MobyClass *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_bits;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xC0 - 0x9C];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
} Type3;

typedef struct {
    u8 pad0[4];
    f32 width;
    f32 beam_width;
    u8 padC[0x30 - 0xC];
    Type3 *beam_moby;
} TeamBarrierVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    TeamBarrierVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
} Moby;

extern u8 *moby_spawn(s32 classId, s32 privateSize);
extern void matrix_normalize_rows_shared(vu0_q *matrix);
extern void moby_update_bounds(void *object);

/* Spawns a class 0x20BA child at self's position and basis, sized from priv->f4 (minimum 1.755). */
void team_barrier_spawn_beam_model(Moby *self)
{
    TeamBarrierVars *priv = self->vars;
    Type3 *child;
    vu0_q scale;
    f32 k;

    priv->beam_moby = (Type3 *)moby_spawn(0x20BA, 0x80);
    if (priv->beam_moby == NULL) {
        return;
    }
    priv->beam_moby->f31 = 0;
    priv->beam_moby->f32 = 0;
    priv->beam_moby->f30 = 0;
    priv->beam_moby->mode_bits |= 0x107;
    priv->beam_moby->f98 = 0;
    priv->beam_moby->f10 = self->position;
    child = priv->beam_moby;
    child->fC0 = self->fC0;
    child->fD0 = self->fD0;
    child->fE0 = self->fE0;
    matrix_normalize_rows_shared(&priv->beam_moby->fC0);
    if (priv->width < 1.755f) {
        priv->beam_width = 1.755f;
        priv->beam_moby->scale = priv->beam_moby->f24->base_scale * 1.755f * 2.0f;
        k = priv->width / 1.755f;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->beam_moby->fE0), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    } else {
        priv->beam_width = priv->width;
        priv->beam_moby->scale = priv->beam_moby->f24->base_scale * priv->width * 2.0f;
        k = 1.755f / priv->width;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->beam_moby->fD0), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    }
    moby_update_bounds(priv->beam_moby);
}
