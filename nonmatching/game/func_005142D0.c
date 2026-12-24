/* Not matching yet: SIZE ours 668 / disc 672 (tools/try_func.py func_005142D0 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
typedef struct { u8 p0[0xA0]; vu0_q fA0; u8 pB0[0x230]; f32 f2E0; u8 p2E4[0x22E0]; f32 f25C4; } Type1;
extern struct { f32 f0; } D_0021DDF4;
extern f32 func_00472690(void);
extern f32 func_004725D8(f32, f32);
extern vu0_q func_00477C98(f32, f32);
extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern void func_00492D80(vu0_q *, vu0_q *, s32, s32);
extern void func_00414EC8(f32, f32, vu0_q *, s32, s32);
extern void func_00493040(vu0_q *, f32 *, s32, f32, f32);
/* Spawns the flash, ripples and drops of a splash at the hero. */
static __inline__ void cp(vu0_q *o, vu0_q v) { *o = v; }
static __inline__ void ax(vu0_q *o, vu0_q v, f32 f) { vu0_q t = vu0_float_x(f); *o = vu0_add_x(v, t); }
static __inline__ void ay(vu0_q *o, vu0_q v, f32 f) { vu0_q t = vu0_float_x(f); *o = vu0_add_y(v, t); }
static __inline__ void az(vu0_q *o, vu0_q v, f32 f) { vu0_q t = vu0_float_x(f); *o = vu0_set_z(v, t); }
static __inline__ void qx(vu0_q *o, vu0_q v, vu0_q t) { __asm__("vaddx.x %0, %1, %2x" : "=j"(*o) : "j"(v), "j"(t)); }
static __inline__ void qy(vu0_q *o, vu0_q v, vu0_q t) { __asm__("vaddx.y %0, %1, %2x" : "=j"(*o) : "j"(v), "j"(t)); }
static __inline__ vu0_q rx(vu0_q v, vu0_q t) { vu0_q o; __asm__("vaddx.x %0, %1, %2x" : "=j"(o) : "j"(v), "j"(t)); return o; }
static __inline__ vu0_q ry(vu0_q v, vu0_q t) { vu0_q o; __asm__("vaddx.y %0, %1, %2x" : "=j"(o) : "j"(v), "j"(t)); return o; }
static __inline__ vu0_q rz(vu0_q v, vu0_q t) { vu0_q o; __asm__("vaddx.z %0, $vf0, %2x\n" : "=j"(o) : "0"(v), "j"(t)); return o; }
void func_005142D0(Type1 *p, s32 ripples, s32 drops, s32 flash) {
    s32 i;
    if (flash) {
        vu0_q out;
        out = p->fA0;
        out = vu0_set_z(out, vu0_load_x(p->f2E0));
        func_00414EC8(2.25f, 1.025f, &out, 3, 0);
    }
    if (ripples > 0) do {
        vu0_q out;
        vu0_q r;
        r = func_00477C98(-0.3f, 0.3f);
        out = vu0_add_xyz(p->fA0, r);
        out = vu0_set_z(out, vu0_load_x(p->f2E0));
        func_00493040(&out, &p->f2E0, -1, func_004725D8(0.3f, 0.6f), 5250.0f);
    } while (--ripples != 0);
    for (i = 0; i < drops; i++) {
        f32 sc[2];
        f32 yaw, speed, x, y, z;
        vu0_q q;
        vu0_q v;
        vu0_q start;
        yaw = func_00472690();
        speed = func_004725D8(D_0021DDF4.f0 * 0.0f * p->f25C4, D_0021DDF4.f0 * 3.0f * p->f25C4);
        __asm__("mfc1 %0, %1" : "=r"(q) : "f"(yaw));
        __asm__("qmtc2.ni %1, $vf15" : "=m"(sc[0]) : "r"(q));
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(q) : "m"(sc[0]) : "vf15");
        sc[0] = vec_x(q);
        sc[1] = vec_x(__builtin_prot3w(q));
        {
        f32 a = sc[0] * speed;
        f32 b = sc[1] * speed;
        x = a; y = b;
        }
        z = func_004725D8(D_0021DDF4.f0 * 3.0f * p->f25C4, D_0021DDF4.f0 * 8.0f * p->f25C4);
        cp(&v, vu0_pack(vu0_pair(vu0_bits(y), vu0_bits(x)), vu0_pair(vu0_bits(z), 0)));
        start = p->fA0;
        {
        vu0_q a = vu0_float_x(vec_x(v) * 8.0f);
        vu0_q b = vu0_float_x(vec_y(v) * 8.0f);
        *&start = rx(start, a);
        *&start = ry(start, b);
        }
        z = func_004725D8(0.0f, 0.2f);
        *&start = vu0_set_z(start, vu0_float_x(p->f2E0 - z));
        {
            s32 color = func_00472560(2);
            s32 life = func_00472590(90, 120);
            func_00492D80(&start, &v, color, life);
        }
    }
}
