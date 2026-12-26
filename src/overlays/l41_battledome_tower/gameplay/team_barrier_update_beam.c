/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x10]; f32 base_scale; } MobyClass;
typedef struct { u8 pad0[0x24]; MobyClass *f24; u8 pad28[4]; u8 f2C; u8 pad2D[0x43]; f32 scale; u8 pad74[0x24]; s32 f98; u8 pad9C[0x24]; vu0_q fC0, fD0, fE0; } Type3;
typedef struct { u8 pad0[4]; f32 width; f32 beam_width; u8 padC[0x24]; Type3 *beam_moby; u8 pad34[8]; f32 rise; } TeamBarrierVars;
typedef struct { u8 pad0[0xAC]; TeamBarrierVars *vars; u8 padB0[0x10]; vu0_q fC0, fD0, fE0; } Moby;

extern s32 D_00222518;
extern void callback_list_append(s32 *, void (*)(void *), void *);
extern void matrix_normalize_rows_shared(vu0_q *);
extern void moby_update_bounds(void *);
extern void team_barrier_draw_beam(void *);
extern s32 moby_sphere_visible_96(Moby *);

/* Sizes an object's child from its owner's scale and basis and queues it for drawing. */
void team_barrier_update_beam(Moby *self)
{
    TeamBarrierVars *priv = self->vars;
    Type3 *child;
    f32 size;
    f32 k;
    vu0_q factor;

    size = priv->rise * priv->width;
    child = priv->beam_moby;
    child->fC0 = self->fC0;
    child->fD0 = self->fD0;
    child->fE0 = self->fE0;
    matrix_normalize_rows_shared(&priv->beam_moby->fC0);
    if (size < 1.755f) {
        priv->beam_width = 1.755f;
        k = size / 1.755f;
        factor = vu0_float_x(k);
        priv->beam_moby->scale = priv->beam_moby->f24->base_scale * 1.755f * 2.0f;
        priv->beam_moby->fE0 = vu0_scale_xyz(priv->beam_moby->fE0, factor);
    } else {
        priv->beam_width = size;
        k = 1.755f / size;
        factor = vu0_float_x(k);
        priv->beam_moby->scale = priv->beam_moby->f24->base_scale * size * 2.0f;
        priv->beam_moby->fD0 = vu0_scale_xyz(priv->beam_moby->fD0, factor);
    }
    if (moby_sphere_visible_96(self) && priv->rise > 0.0f) {
        callback_list_append(&D_00222518, team_barrier_draw_beam, self);
    }
    priv->beam_moby->f2C = 0xFF;
    priv->beam_moby->f98 = priv->beam_moby->f24->f10;
    moby_update_bounds(priv->beam_moby);
    priv->beam_moby->f98 = 0;
}
