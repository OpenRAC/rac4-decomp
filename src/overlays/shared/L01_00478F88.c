/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x26E4];
    s32 f26E4;
} Hero;
typedef struct {
    u8 pad0[0x20];
    vu0_q end;
    u8 pad30[0x98 - 0x30];
    Hero *hero;
} Vars;
typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;
extern vu0_q *D_00222B10;
extern struct {
    u32 *colors;
    void *texcoords;
} D_00222B14;
extern vu0_q D_002301C0;
extern u8 D_003AC8C0[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0046C978(Moby *, s32, vu0_q *);
extern s32 func_00547D58(s32, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Draws the beam of an object: a quad that faces the camera, from its muzzle to where it ends, in another color while its owner is far down the list. */
void func_L01_00478F88(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q point;

    if (vars) {
        u32 near, far;
        vu0_q from, end, side, wide;
        vu0_q saved[2];

        func_0046C978(moby, 1, &point);
        near = 0xFF0000FF;
        if (func_00547D58(vars->hero->f26E4, 10) >= 9) {
            near = 0xFFAF0000;
        }
        far = 0xFF002FFF;
        if (func_00547D58(vars->hero->f26E4, 10) >= 9) {
            far = 0xFFFF2F00;
        }
        func_0044D538(&D_00222B10, 0x16);
        func_0044D2B8(&D_00222B10, 1, 1, 1);
        D_00222B14.colors[0] = near;
        D_00222B14.colors[1] = near;
        D_00222B14.colors[2] = far;
        D_00222B14.colors[3] = far;
        func_00453718(D_00222B14.texcoords, entry(D_003AC8C0, 3), 0x20);
        end = vars->end;
        from = point;
        {
            vu0_q view = vu0_sub_xyz(D_002301C0, from);
            vu0_q along = vu0_sub_xyz(end, from);
            side = vu0_cross_xyz(along, view, along);
        }
        wide = vu0_resize_in(side, 0.05f, saved);
        set_vec(&side, &wide);
        D_00222B10[0] = vu0_add_xyz(from, side);
        wide = vu0_scale_xyz(wide, vu0_const_x(0x40000000));
        D_00222B10[1] = vu0_sub_xyz(from, side);
        D_00222B10[2] = vu0_add_xyz(end, wide);
        D_00222B10[3] = vu0_sub_xyz(end, wide);
        func_0044DAB0(&D_00222B10, 1);
    }
}
