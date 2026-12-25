/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

/* What a lightning rod keeps for itself. */
typedef struct {
    s32 near[5];
    u8 pad14[0x28 - 0x14];
    s32 crackle;
    s32 struck;
    s32 power;
    s32 flash;
    s32 glow;
    s32 ends[2];
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0x100 - 0xB0];
} Moby;

/* How bright the lightning is now, -1 when there is none. */
extern f32 D_00223448[1];
extern Moby *D_00222794;
extern f32 D_0022260C;
extern Moby *D_002941C0[];
extern u8 D_0039C990[];
extern s32 D_002225A0;
extern s32 D_0022251C;

extern s32 func_00472E40(s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_L11_00408DE8(Moby *, Moby *, void *);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern void func_0044E7A8(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_00453CE8(s32 *);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L11_00408A98(Moby *);

/* True one time in a number of times. */
static __inline__ s32 one_in(s32 times) {
    return func_00472E40(times) == 0;
}

/* Whether lightning strikes a rod now: only when it is on the screen, and then every other time. */
static __inline__ s64 is_struck(Moby *self) {
    s64 hit = 0;

    if (func_0047C6F8(vu0_set_w(self->position, vu0_w_const(0x3F00)), 100000.0f, 0) != -1 && D_00223448[0] > 0.45f) {
        hit = one_in(2);
    }
    return hit;
}

/* A lightning rod: sparks between its ends from time to time, is struck by lightning, and passes it on to its neighbours. */
void func_L11_00408688(Moby *self) {
    Vars *vars = self->vars;
    s32 i;

    if (D_00223448[0] == -1.0f && func_00472E40(3) == 0 && vars->crackle <= 0 && vars->ends[0] != -1 && vars->ends[1] != -1) {
        vars->crackle = func_00472E70(20, 40) * 50.0f;
        func_L11_00408DE8(D_002941C0[vars->ends[0]], D_002941C0[vars->ends[1]], D_0039C990);
    }
    if (is_struck(self) & 0xFF) {
        vu0_q way, sky;
        u64 xy, zw;

        vars->struck = 1;
        if (D_00223448[0] > 0.9f) {
            vars->power = 300;
        } else {
            vars->power = 100;
        }
        D_00223448[0] = -1.0f;
        xy = vu0_xy_zero();
        zw = vu0_zw_const(0x44160000);
        way = vu0_pack(xy, zw);
        sky = vu0_add_xyz(self->position, way);
        func_0044E7A8(&D_002225A0, &self->position, &sky, 25, 2, 1, D_0039C990, 0, 0, 0xFFFFAAAA);
    }
    if (vars->struck == 1) {
        if (vars->ends[0] != -1 && vars->ends[1] != -1) {
            func_L11_00408DE8(D_002941C0[vars->ends[0]], D_002941C0[vars->ends[1]], D_0039C990);
        }
        vars->struck = 0;
        vars->flash = 25;
        vars->glow = 150;
        vars->crackle = func_00472E70(20, 40) * 50.0f;
        if (vars->power > 10) {
            s32 blue = 0x7F7F5050;

            for (i = 0; i < 5; i++) {
                if (vars->near[i] != -1 && func_00472E40(2)) {
                    Moby *next = &D_00222794[vars->near[i]];
                    Vars *other = next->vars;

                    if (other->glow == 0 && D_0022260C < 0.95f) {
                        other->struck = 1;
                        other->power = vars->power - func_00472E70(40, 60);
                        func_0044E7A8(&D_002225A0, &self->position, &next->position, func_00472EB8(0.5f, 1.0f) * 50.0f, 2, 1,
                                      D_0039C990, 0, 0, blue);
                        func_004E2EF0(0, 0, self);
                    }
                }
            }
        }
    }
    func_00453CE8(&vars->glow);
    func_00453CE8(&vars->crackle);
    func_00449A28(&D_0022251C, func_L11_00408A98, self);
}
