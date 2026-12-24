/* Not matching yet: BYTES 34/520 (tools/try_func.py func_L00_006123E8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) { return pcpyld_asm(zw, xy); }

typedef struct { s32 x, y, z; } V3;
extern u8 *func_00510BE8(s32);
extern s32 func_00453508(void *);
extern void func_00490AC8(void *);
extern u32 func_00453C68(u32, u32, f32);

/* Moves a particle, releases it outside 2..1021 or when its timer ends, and fades it. */
void func_L00_006123E8(u8 *e) {
    V3 *data = (V3 *)(e + 0x20);
    vu0_q vel = join(vu0_load_pair(data->x, data->y), vu0_load_pair(data->z, 0));
    vu0_q p;
    s32 bad;
    if (((s32 *)data)[7] == 1) {
        u8 *h = func_00510BE8(0);
        V3 *offset = (V3 *)(e + 0x30);
        vu0_q base = *(vu0_q *)(h + 0xA0);
        vu0_q off = join(vu0_load_pair(offset->x, offset->y), vu0_load_pair(offset->z, 0));
        vu0_q step = vel;
        vu0_q sum = vu0_add_xyz(base, off);
        *(vu0_q *)(e + 0x10) = sum;
        sum = vu0_add_xyz(sum, step);
        *(vu0_q *)(e + 0x10) = sum;
        sum = vu0_sub_xyz(sum, base);
        vec_unpack((f32 *)offset, sum);
    } else {
        vu0_q step = vu0_from_quad(vel);
        *(vu0_q *)(e + 0x10) = vu0_add_xyz(*(vu0_q *)(e + 0x10), step);
    }
    p = *(vu0_q *)(e + 0x10);
    bad = 0;
    {
        f32 f = vec_x(p);
        if (f < 2.0f || f > 1021.0f) {
            bad = 1;
        } else {
            f = vec_y(p);
            if (f < 2.0f || f > 1021.0f) {
                bad = 1;
            } else {
                f = vec_z(p);
                if (f < 2.0f || f > 1021.0f) bad = 1;
            }
        }
    }
    if ((u8)bad || func_00453508(e + 0xA)) {
        func_00490AC8(e);
    } else {
        s32 n = *(s16 *)(e + 0xA);
        if (n < 300) {
            *(u32 *)(e + 4) = func_00453C68(*(u32 *)(e + 4) & 0xFFFFFF, *(u32 *)(e + 4), (f32)(n - 1) / (f32)n);
        }
    }
}
