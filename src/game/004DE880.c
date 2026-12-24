/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct { u8 texture; u8 pad1; u8 flags; u8 type; u8 pad4[4]; f32 angle; u32 color; vu0_q pos; } Star;
typedef struct { u8 pad0[8]; s16 count; u8 padA[0x1C - 0xA]; Star *stars; } Sky;
extern struct { Sky *p; } D_00221CF0;
extern s32 func_00472560(s32);
extern s32 func_001633D0(void);
extern f32 func_00472690(void);
extern f32 func_00472630(f32, f32);

/* Puts the alpha byte on a colour. */
static __inline__ s32 add_alpha(s32 alpha, s32 color) { return alpha + color; }

/* Scatters the twinkling stars of the sky over its dome with a random size and colour. */
void func_004DE880(s32 count, s32 moving) {
    s32 i;

    D_00221CF0.p->count = count;
    for (i = 0; i < D_00221CF0.p->count; i++) {
        Star *s = &D_00221CF0.p->stars[i];
        f32 size, yaw, pitch;
        f32 a[2];
        s32 tint, alpha, vf15;

        *(u16 *)&s->color = func_00472560(0x100);
        s->texture = func_00472560(2);
        s->flags = (func_001633D0() >> 16) & 1;
        s->type = 0x48;
        s->angle = func_00472690();
        size = (func_00472560(0x58) + 0x38) * 0.00390625f;
        if (0.4f < size) {
            s->flags = 1;
        }
        s->pos = vu0_set_w(s->pos, vu0_w_float(size));
        yaw = func_00472690();
        pitch = func_00472630(-1.0f, 1.0f);
        pitch *= -fabs_asm(pitch);
        pitch *= 3.1415927f;
        vu0_sin_cos(yaw, a, vf15);
        {
            f32 x0 = a[0], y0 = a[1], x1, y1;

            vu0_sin_cos(pitch, a, vf15);
            x1 = a[0];
            y1 = a[1];
            if (moving) {
                x1 = fabs_asm(x1);
            }
            s->pos = vu0_set_xyz(s->pos, vu0_join(vu0_quad_floats(y0 * y1 * 50.0f, x0 * y1 * 50.0f), vu0_z_and_zero(x1 * 50.0f)));
        }
        tint = func_00472560(0x20);
        alpha = func_00472560(0x38) << 24;
        if ((func_001633D0() >> 16) & 1) {
            s->color = add_alpha(alpha, (tint << 16) + 0x38505050);
        } else {
            s->color = add_alpha(alpha, (tint << 8) + 0x38505050) | tint;
        }
    }
}
