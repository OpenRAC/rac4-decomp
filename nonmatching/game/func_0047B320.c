/* Not matching yet: SIZE ours 900 / disc 904 (tools/try_func.py func_0047B320 --diff). Not part of the build. */
/* cflags: -fno-opt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef void (*Fn)(s32, s32 *, s32, s32, s32, f32, f32);

extern s32 D_0021EE28;
extern void func_0046C1D8(u8 *, s32 *, s32 *);
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern s32 func_00472590(s32, s32);
extern s32 func_0043DAF0(void *, s32, s32, s32, vu0_q, void *, vu0_q, s32, f32, f32, s32, s32, s32, s32);
extern Fn *func_0046D408(s32, s32);

/* v turned by the three columns of m. */
/* Throws up to 15 pieces off a broken moby, one for each set bit of the mask, then hands them to a class callback. */
void func_0047B320(u8 *moby, s32 mask, vu0_q base, f32 speed_min, f32 speed_max, f32 rise_min, f32 rise_max, u8 type,
                   s32 life, f32 x5, f32 x6, s32 g, s32 c, s32 d, f32 x0, f32 one, s32 h, s32 h2, u8 *parent, s32 k) {
    s32 pieces[15];
    s32 n0, n1;
    vu0_q velocity;
    s32 count = 0;
    s32 i;
    f32 heading, scale, r, r2;
    Fn *callback;

    if (!parent) parent = moby;
    for (i = count; i < 15; i++) {
        if (((mask >> i) ^ 1) & 1) continue;
        func_0046C1D8(moby, &n0, &n1);
        heading = func_00472690();
        scale = func_004725D8(speed_min, speed_max) * 0.016666668f;
        {
            f32 sc[2];
            vu0_q pair = vu0_mp_c60(heading);
            f32 x, y;
            u64 zw = vu0_xy_zero();
            vu0_q v;
            sc[0] = vec_x(pair);
            sc[1] = vec_y(pair);
            x = sc[0] * scale;
            y = sc[1] * scale;
            v = vu0_pack(vu0_pair(vu0_word(y), vu0_word(x)), zw);
            __asm__("vmove.xyz %0, %1" : "+j"(velocity) : "j"(v));
        }
        velocity = vu0_set_z(velocity, vu0_float_x(func_004725D8(rise_min, rise_max) * 0.016666668f));
        if (D_0021EE28) {
            const vu0_q *m = (vu0_q *)(moby + 0xC0);
            __asm__("vmulax.xyzw ACC, %0, %1x" : : "j"(m[0]), "j"(velocity));
            __asm__("vmadday.xyzw ACC, %0, %1y" : : "j"(m[1]), "j"(velocity));
            __asm__("vmaddaz.xyzw ACC, %0, %1z" : : "j"(m[2]), "j"(velocity));
            __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=j"(velocity) : "j"(velocity));
        }
        velocity = vu0_add_xyz(velocity, base);
        if (x6 == -1.0f) r = func_004725D8(200.0f, 350.0f);
        else r = func_004725D8(x6 * 0.75f, x6 * 1.25f);
        if (x5 == -1.0f) r2 = func_004725D8(10.0f, 20.0f);
        else r2 = func_004725D8(x5 * 0.75f, x5 * 1.25f);
        life = life > 180 ? func_00472590(180, life) : life;
        {
            vu0_q rot = *(vu0_q *)(moby + 0xF0);
            s32 piece = func_0043DAF0(parent, 2, *(s16 *)(moby + 0xBC), i, *(vu0_q *)(moby + 0x10), &rot, velocity, type, r, r2, life, g, 0x80, k);
            pieces[count] = piece;
            if (piece) count++;
        }
    }
    if (c) {
        callback = func_0046D408(0x1CD7, 4);
        if (callback) (*callback)(count, pieces, d, 7, 5, x0, -100000.0f);
    }
}
