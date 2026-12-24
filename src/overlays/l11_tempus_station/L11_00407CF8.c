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
extern f32 D_002233C8[1];
extern Moby *D_00222714;
extern f32 D_0022258C;
extern Moby *D_00294140[];
extern u8 D_0039CA10[];
extern s32 D_00222520;
extern s32 D_0022249C;

extern s32 func_00472560(s32);
extern s32 func_00472590(s32, s32);
extern f32 func_004725D8(f32, f32);
extern void func_L11_00408458(Moby *, Moby *, void *);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_0044E100(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, s32);
extern s32 func_004E1F90(s32, s32, Moby *);
extern s32 func_004534D0(s32 *);
extern void func_004493E8(void *, void (*)(Moby *), Moby *);
extern void func_L11_00408108(Moby *);

/* True one time in a number of times. */
static __inline__ s32 one_in(s32 times) {
    return func_00472560(times) == 0;
}

/* Whether lightning strikes a rod now: only when it is on the screen, and then every other time. */
static __inline__ s64 is_struck(Moby *self) {
    s64 hit = 0;

    if (func_0047BDC0(vu0_set_w(self->position, vu0_w_const(0x3F00)), 100000.0f, 0) != -1 && D_002233C8[0] > 0.45f) {
        hit = one_in(2);
    }
    return hit;
}

/* A lightning rod: sparks between its ends from time to time, is struck by lightning, and passes it on to its neighbours. */
void func_L11_00407CF8(Moby *self) {
    Vars *vars = self->vars;
    s32 i;

    if (D_002233C8[0] == -1.0f && func_00472560(3) == 0 && vars->crackle <= 0 && vars->ends[0] != -1 && vars->ends[1] != -1) {
        vars->crackle = func_00472590(20, 40) * 60.0f;
        func_L11_00408458(D_00294140[vars->ends[0]], D_00294140[vars->ends[1]], D_0039CA10);
    }
    if (is_struck(self) & 0xFF) {
        vu0_q way, sky;
        u64 xy, zw;

        vars->struck = 1;
        if (D_002233C8[0] > 0.9f) {
            vars->power = 300;
        } else {
            vars->power = 100;
        }
        D_002233C8[0] = -1.0f;
        xy = vu0_xy_zero();
        zw = vu0_zw_const(0x44160000);
        way = vu0_pack(xy, zw);
        sky = vu0_add_xyz(self->position, way);
        func_0044E100(&D_00222520, &self->position, &sky, 30, 2, 1, D_0039CA10, 0, 0, 0xFFFFAAAA);
    }
    if (vars->struck == 1) {
        if (vars->ends[0] != -1 && vars->ends[1] != -1) {
            func_L11_00408458(D_00294140[vars->ends[0]], D_00294140[vars->ends[1]], D_0039CA10);
        }
        vars->struck = 0;
        vars->flash = 30;
        vars->glow = 180;
        vars->crackle = func_00472590(20, 40) * 60.0f;
        if (vars->power > 10) {
            s32 blue = 0x7F7F5050;

            for (i = 0; i < 5; i++) {
                if (vars->near[i] != -1 && func_00472560(2)) {
                    Moby *next = &D_00222714[vars->near[i]];
                    Vars *other = next->vars;

                    if (other->glow == 0 && D_0022258C < 0.95f) {
                        other->struck = 1;
                        other->power = vars->power - func_00472590(40, 60);
                        func_0044E100(&D_00222520, &self->position, &next->position, func_004725D8(0.5f, 1.0f) * 60.0f, 2, 1,
                                      D_0039CA10, 0, 0, blue);
                        func_004E1F90(0, 0, self);
                    }
                }
            }
        }
    }
    func_004534D0(&vars->glow);
    func_004534D0(&vars->crackle);
    func_004493E8(&D_0022249C, func_L11_00408108, self);
}
