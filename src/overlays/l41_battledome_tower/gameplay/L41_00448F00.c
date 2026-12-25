/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x10]; f32 f24; } Type4;
typedef struct { u8 pad0[0x24]; Type4 *f24; u8 pad28[4]; u8 f2C; u8 pad2D[0x43]; f32 f70; u8 pad74[0x24]; s32 f98; u8 pad9C[0x24]; vu0_q fC0, fD0, fE0; } Type3;
typedef struct { u8 pad0[4]; f32 f4; f32 f8; u8 padC[0x24]; Type3 *f30; u8 pad34[8]; f32 f3C; } Type2;
typedef struct { u8 pad0[0xAC]; Type2 *fAC; u8 padB0[0x10]; vu0_q fC0, fD0, fE0; } Type1;

extern s32 D_00222518;
extern void callback_list_append(s32 *, void (*)(void *), void *);
extern void func_L01_006518F8(vu0_q *);
extern void moby_update_bounds(void *);
extern void func_L41_00449608(void *);
extern s32 func_L41_00449080(Type1 *);

/* Sizes an object's child from its owner's scale and basis and queues it for drawing. */
void func_L41_00448F00(Type1 *self)
{
    Type2 *priv = self->fAC;
    Type3 *child;
    f32 size;
    f32 k;
    vu0_q factor;

    size = priv->f3C * priv->f4;
    child = priv->f30;
    child->fC0 = self->fC0;
    child->fD0 = self->fD0;
    child->fE0 = self->fE0;
    func_L01_006518F8(&priv->f30->fC0);
    if (size < 1.755f) {
        priv->f8 = 1.755f;
        k = size / 1.755f;
        factor = vu0_float_x(k);
        priv->f30->f70 = priv->f30->f24->f24 * 1.755f * 2.0f;
        priv->f30->fE0 = vu0_scale_xyz(priv->f30->fE0, factor);
    } else {
        priv->f8 = size;
        k = 1.755f / size;
        factor = vu0_float_x(k);
        priv->f30->f70 = priv->f30->f24->f24 * size * 2.0f;
        priv->f30->fD0 = vu0_scale_xyz(priv->f30->fD0, factor);
    }
    if (func_L41_00449080(self) && priv->f3C > 0.0f) {
        callback_list_append(&D_00222518, func_L41_00449608, self);
    }
    priv->f30->f2C = 0xFF;
    priv->f30->f98 = priv->f30->f24->f10;
    moby_update_bounds(priv->f30);
    priv->f30->f98 = 0;
}
