/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
/* The level05 routines traverse64pointer entries at this address. */
extern void *collision_toggle_mobys[];

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 f24;
} Type4;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[4];
    Type4 *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 f34;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xC0 - 0x9C];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
} Type3;

typedef struct {
    u8 pad0[0x11C];
    f32 f11C;
    u8 pad120[4];
    Type3 *f124;
    u8 pad128[0x134 - 0x128];
    f32 f134;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Type2 *fAC;
    u8 padB0[0xC0 - 0xB0];
    vu0_q fC0;
    vu0_q fD0;
    vu0_q fE0;
} Type1;

extern u8 *moby_spawn(s32 classId, s32 privateSize);
extern void func_L01_006518F8(vu0_q *matrix);
extern void moby_update_bounds(void *object);

/* Spawns a class 0x20BA child at self's position and basis, sized from priv->f11C (minimum 1.755), and records it in the first free slot of `collision_toggle_mobys`. */
void func_L05_003E6710(Type1 *self)
{
    Type2 *priv = self->fAC;
    Type3 *child;
    vu0_q scale;
    f32 k;
    s32 i;

    priv->f124 = (Type3 *)moby_spawn(0x20BA, 0x80);
    if (priv->f124 == NULL) {
        return;
    }
    priv->f124->f31 = 0;
    priv->f124->f32 = 0;
    priv->f124->f30 = 0;
    priv->f124->f34 |= 0x107;
    priv->f124->f98 = 0;
    priv->f124->f10 = self->f10;
    child = priv->f124;
    child->fC0 = self->fC0;
    child->fD0 = self->fD0;
    child->fE0 = self->fE0;
    func_L01_006518F8(&priv->f124->fC0);
    if (priv->f11C < 1.755f) {
        priv->f134 = 1.755f;
        priv->f124->f70 = priv->f124->f24->f24 * 1.755f * 2.0f;
        k = priv->f11C / 1.755f;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->f124->fE0), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    } else {
        priv->f134 = priv->f11C;
        priv->f124->f70 = priv->f124->f24->f24 * priv->f11C * 2.0f;
        k = 1.755f / priv->f11C;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->f124->fD0), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    }
    for (i = 0; i < 64; i++) {
        if (collision_toggle_mobys[i] == NULL) {
            collision_toggle_mobys[i] = priv->f124;
            break;
        }
    }
    moby_update_bounds(priv->f124);
}
