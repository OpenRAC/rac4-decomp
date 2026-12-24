/* Not matching yet: SIZE ours 308 / disc 324 (tools/try_func.py func_0046C448 --diff). Not part of the build. */
/* cflags: @ee32-040921 -O2 -G0 */
#include "vu0.h"
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) vu0_v4;
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE50(void *, void *, f32);
extern void func_0038D080(void *, long);

s32 func_0046C448(u8 *moby, vu0_v4 *out_center, vu0_v4 *out_points, s32 bangle) {
    u8 *cls = *(u8 **)(moby + 0x24);
    s32 n = *(s16 *)(cls + 0x2E);
    u8 *t;
    u8 *e;
    u8 *k;
    s32 point_count, i;
    vu0_v4 *p;
    if (n == 0) return 0;
    t = cls + (n << 4);
    e = (u8 *)(bangle + (s32)t);
    if (e[1] == 0xFF) return 0;
    k = t + (e[1] << 4);
    func_0038CE50(out_center, k, *(f32 *)(moby + 0x2C) * (1.0f / 1024.0f));
    k += 0x10;
    func_0038D000(out_center, out_center, moby + 0xC0);
    vec_add_ab(out_center, out_center, moby + 0x10);
    point_count = *(s16 *)(k + 6);
    if (out_points != 0 && point_count > 0) {
        p = out_points;
        i = point_count;
        do {
            i--;
            func_0038D080(p, *(long *)k);
            k += 8;
            func_0038CE20(p, p, *(f32 *)(moby + 0x2C) * (1.0f / 1024.0f));
            p->w = 1.0f;
            p++;
        } while (i);
    }
    return point_count;
}
