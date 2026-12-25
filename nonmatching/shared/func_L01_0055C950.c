/* Not matching yet: SIZE ours 652 / disc 656 (tools/try_func.py func_L01_0055C950 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} D_00222B14;
extern u8 D_003AC8C0[];
extern s32 D_003B6D90[];
extern vu0_q D_002301C0;

/* An entry of a table of 0x20 byte entries. */
static __inline__ const TexCoord *entry(const u8 *table, s32 index) {
    return (const TexCoord *)(table + index * 0x20);
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

static __inline__ void scale_to(vu0_q *v, f32 k) {
    *v = vu0_scale_xyz(*v, vu0_float_x(k));
}

static __inline__ void set_texcoords(const TexCoord *base, f32 u) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B14.texcoords[i].u = base[i].u + u;
        D_00222B14.texcoords[i].v = base[i].v + 0.0f;
    }
}

static __inline__ void set_colors(u32 a, u32 b, u32 c, u32 d) {
    D_00222B14.colors[0] = a;
    D_00222B14.colors[1] = b;
    D_00222B14.colors[2] = c;
    D_00222B14.colors[3] = d;
}

static __inline__ void grow(vu0_q *v, f32 length, vu0_q *saved) {
    *v = vu0_resize_in(*v, length, saved);
}

static __inline__ void strip(const vu0_q *from_, const vu0_q *to_, f32 width, f32 height, f32 taper) {
    vu0_q saved[2];
    vu0_q eye = vu0_sub_xyz(D_002301C0, *from_);
    vu0_q along = vu0_sub_xyz(*to_, *from_);
    vu0_q t, lift, side, near_side, far_side;

    t = vu0_cross_xyz(along, eye, along);
    t = vu0_resize_in(t, width, saved);
    side = t;
    set_vec(&t, &eye);
    lift = vu0_resize_copy_in(t, -height, saved);
    far_side = vu0_sub_xyz(lift, side);
    t = side;
    near_side = vu0_add_xyz(t, lift);
    D_00222B10[0] = vu0_add_xyz(*from_, near_side);
    D_00222B10[1] = vu0_add_xyz(*from_, far_side);
    near_side = vu0_scale_xyz(near_side, vu0_float_x(taper));
    far_side = vu0_scale_xyz(far_side, vu0_float_x(taper));
    D_00222B10[2] = vu0_add_xyz(*to_, near_side);
    D_00222B10[3] = vu0_add_xyz(*to_, far_side);
}

/* Draws a textured strip that faces the camera from one point to another, with its own width factor at the far end, four corner colors and a scrolling texture. */
void func_L01_0055C950(vu0_q from, vu0_q to, s32 texture, s32 blend, u32 color0, u32 color1, u32 color2, u32 color3,
                       f32 width, f32 taper, f32 scroll) {

    func_0044D538(&D_00222B10, texture);
    func_0044D2B8(&D_00222B10, D_003B6D90[blend], 1, 1);
    set_texcoords(entry(D_003AC8C0, 3), scroll);
    set_colors(color0, color1, color2, color3);
    strip(&from, &to, width, 0.0f, taper);
    func_0044DAB0(&D_00222B10, 1);
}
