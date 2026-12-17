/* cflags: -ffast-math */
#include "vu0.h"
typedef struct {
    u8 flags;
    int id, arg;
    s16 angle[3];
    u16 pos[3];
    u8 pad[8];
    u16 tmp;
} Msg;
extern f32 func_00453BA0(f32);
extern void func_L00_00703430(Msg *);
void func_L00_006EF3D8(u8 *p, int arg, int first, int extra, int alt) {
    Msg m __attribute__((aligned(16)));
    if (alt) {
        m.angle[0] = ((int)(func_00453BA0(*(f32 *)(p + 0x230)) * 5215.18896f) << 16) >> 16;
        m.angle[1] = ((int)(func_00453BA0(*(f32 *)(p + 0x234)) * 5215.18896f) << 16) >> 16;
        m.angle[2] = (int)(func_00453BA0(*(f32 *)(p + 0x238)) * 5215.18896f);
    } else {
        vu0_q v = *(vu0_q *)(p + 0x1f0);
        f32 x, y, z;
        x = vec_x(v);
        x = x > 1024.0f ? 1024.0f : x;
        x = x < 0.0f ? 0.0f : x;
        m.tmp = ((u32)(int)(x * 64.0f) << 16) >> 16;
        m.pos[0] = m.tmp;
        y = vec_y(v);
        y = y > 1024.0f ? 1024.0f : y;
        y = y < 0.0f ? 0.0f : y;
        m.tmp = ((u32)(int)(y * 64.0f) << 16) >> 16;
        m.pos[1] = m.tmp;
        z = vec_z(v);
        z = z > 1024.0f ? 1024.0f : z;
        z = z < 0.0f ? 0.0f : z;
        m.tmp = ((u32)(int)(z * 64.0f) << 16) >> 16;
        m.pos[2] = m.tmp;
        m.angle[0] = ((int)(func_00453BA0(*(f32 *)(p + 0x200)) * 5215.18896f) << 16) >> 16;
        m.angle[1] = ((int)(func_00453BA0(*(f32 *)(p + 0x204)) * 5215.18896f) << 16) >> 16;
        m.angle[2] = (int)(func_00453BA0(*(f32 *)(p + 0x208)) * 5215.18896f);
    }
    m.id = *(int *)p;
    m.arg = arg;
    if (first)
        m.flags = 1;
    else if (alt)
        m.flags = 4;
    else
        m.flags = 0;
    if (p[0x2e0])
        m.flags |= 8;
    if (extra)
        m.flags |= 2;
    func_L00_00703430(&m);
}
