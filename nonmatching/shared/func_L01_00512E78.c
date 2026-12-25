/* Not matching yet: SIZE ours 872 / disc 876 (tools/try_func.py func_L01_00512E78 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct Target {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x24 - 0x20];
    u8 *f24;
    u8 pad28[4];
    u8 f2C;
    u8 pad2D[7];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
    u8 pad9C[0xF0 - 0x9C];
    vu0_q fF0;
} Target;

typedef struct {
    u8 pad0[0x3C];
    void *f3C;
    u8 pad40[0];
} Slot;

typedef struct {
    u8 pad0[0xE0];
    s32 fE0;
    u8 padE4[4];
    s32 fE8;
    s32 fEC;
    f32 fF0;
    f32 fF4;
    f32 fF8;
    s32 fFC;
    u8 pad100[0x10];
    s16 f110;
    s16 f112;
    s32 f114;
    u8 pad118[4];
    Target *f11C;
    u8 pad120[0x10];
    f32 f130;
} Vars;

extern Slot D_002423C0[];
extern s32 D_0021DE10;
extern s32 D_002227A0[];
extern s32 *D_00297680[];
extern s32 func_L01_005131E8(u8 *);
extern void func_L01_00513790(u8 *);
extern u8 *func_00474DD0(Target *, s32, s32);
extern void func_004777C8(u8 *, vu0_q, s32, f32, f32);
extern s32 func_004E2038(s32, s32, u8 *, s32);
extern u8 *func_00453EB0(s16);
extern void func_004E1AE8(s32);
extern s32 func_004E1978(u8 *, s16);
extern s32 func_004534D0(s32 *);
extern f32 func_004539F0(f32, f32);
extern void func_0047B6A8(Target *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);

/* Updates an object's thrown part: on its first strike it sets it off with a sound and a flash, keeps the part
 * at the object, turns it along the object's path and drives its looping effect. */
void func_L01_00512E78(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    Target *part;

    if (func_L01_005131E8(moby)) {
        return;
    }
    part = vars->f11C;
    if (part != 0) {
        u8 *point;

        if (part->f2C == 0xFF || D_002423C0[part->f2C].f3C != part) {
            point = 0;
        } else {
            point = func_00474DD0(part, 0x800, 0);
        }
        vars->f11C->f2C = 0xFF;
        if (point != 0 && moby[0x20] != 2) {
            u8 *entry;
            f32 *velocity;
            vu0_q dir;
            u64 xy, zw;

            moby[0x20] = 2;
            func_004777C8(moby, *(vu0_q *)(moby + 0x10), -1, 5.0f, 13.0f);
            if (vars->f112 >= 0) {
                func_004E2038(vars->f112, 0, moby, vars->f114);
            }
            vars->f11C->f34 |= 0x41;
            vars->f11C->f98 = 0;
            entry = func_00453EB0(vars->fEC);
            if (entry != 0 && *(u8 **)(entry + 0x1C) == moby && entry[0x10] != 0) {
                func_004E1AE8(vars->fEC);
                vars->fEC = -1;
            }
            vars->fEC = -1;
            vars->fFC = 0xF0;
            velocity = &vars->fF0;
            zw = vu0_load_pair(velocity[2], D_002227A0[0]);
            xy = vu0_load_pair(velocity[0], velocity[1]);
            dir = vu0_join(xy, zw);
            func_0047B6A8(vars->f11C, 0xFF,
                          vu0_resize_copy(dir, vars->f130 * (1.0f / 60.0f) * 0.6f),
                          1, 0x23, 0.5f, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        }
    }
    func_L01_00513790(moby);
    if (vars->f11C != 0) {
        vars->f11C->f10 = *(vu0_q *)(moby + 0x10);
        vars->f11C->fF0 = *(vu0_q *)(moby + 0xF0);
    }
    if (D_0021DE10 == 5 || D_0021DE10 == 0x19) {
        s32 *path = D_00297680[vars->fE8];
        vu0_q *points = (vu0_q *)path;
        vu0_q first = points[1];
        vu0_q last = points[path[0]];

        *(f32 *)((u8 *)vars->f11C + 0xF8) = func_004539F0(vec_x(last) - vec_x(first), vec_y(last) - vec_y(first));
    }
    if (moby[0x20] == 2) {
        if (func_004534D0(&vars->fFC) && vars->fE0 == 0) {
            vars->f11C->f34 &= 0xFFBE;
            vars->f11C->f98 = *(s32 *)(vars->f11C->f24 + 0x10);
            moby[0x20] = 1;
        }
    }
    if (moby[0x20] != 0 && moby[0x20] != 2) {
        if (vars->f110 >= 0) {
            if (!func_004E1978(moby, vars->fEC)) {
                vars->fEC = func_004E2038(vars->f110, 4, moby, vars->f114);
            }
        }
    }
}
