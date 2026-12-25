/* Not matching yet: SIZE ours 1060 / disc 1064 (tools/try_func.py func_004E5C10 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Hero *, s32, s32, s32, s32);
} Methods;

struct Hero {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0x88];
    vu0_q position;
    u8 padB0[0x2662 - 0xB0];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    s32 f2EF0;
};

typedef struct {
    u8 pad0[0xAC];
    s32 fAC;
} Object;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    vu0_q turn;
    u8 pad30[0x54];
    s16 count;
    s16 move;
    u8 pad88[0x2C];
    s32 fB4;
    u8 padB8[8];
    u8 red;
    u8 padC1[3];
    u8 green;
    u8 padC5[3];
    u8 blue;
    u8 padC9[7];
    f32 near;
    f32 far;
    f32 nearIntensity;
    f32 farIntensity;
    u8 padE0[0x110];
    Object *objects[1];
} Scene;

typedef struct {
    u8 pad0[0xB0];
    f32 scale;
} View;

typedef struct {
    u8 pad0[8];
    u8 *tree;
    void *branch;
} Talk;

typedef struct {
    void (*fn)(s32);
    s32 arg;
} Callback;

extern f32 D_002211D0;
extern s32 D_002214D0[];
extern s32 *D_0021DDA4[];
extern Scene D_00237000;
extern s32 D_0023AB10[];
extern s32 D_002211E0[];
extern s32 D_0021EE0C;
extern s32 D_002211F0;
extern s32 D_002211F4;
extern u8 D_0022122C;
extern u8 D_0022122D;
extern u8 D_0022122E;
extern f32 D_00221230;
extern f32 D_00221234;
extern f32 D_00221238;
extern f32 D_0022123C;
extern View D_00237240;
extern s32 D_0021EDD4[];
extern Hero *D_003367B8[];
extern Talk D_0023EE00;
extern Callback D_0021EE10;
extern s32 D_0023A860[];
extern s32 D_0021EDC4[];
extern s32 D_0021EE14;

extern void func_004494E8(s32, s32);
extern s32 func_00489FA0(void *, s32, s32, void *, void *);
extern void func_004E49D0(void);
extern void func_004E7638(void);
extern void func_004E7520(void);
extern void func_00463C68(void);
extern void func_004E5590(void);
extern void func_004472E0(s32);
extern void func_00447BA8(void);
extern void func_0046BDD0(void *);
extern void func_004E55C0(s32);
extern f32 func_00473FE8(vu0_q, s32, s32, f32, f32);
extern void func_005239C8(Hero *);
extern void func_0051FDC0(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void func_0048F4C0(void *, void *, s32);
extern void func_00489498(s32);

/* Moves a point to the ground height below it if that is above 2 and within `limit`. */
static __inline__ void snap_to_ground(vu0_q *point, f32 limit) {
    f32 ground = func_00473FE8(*point, 0, 0, 0.5f, 32.0f);
    if (ground > 2.0f && fabsf(vec_z(*point) - ground) < limit) {
        *point = vu0_set_z(*point, vu0_float_x(ground));
    }
}

/* Ends the in-engine scene: fades, restores the saved fog and view, removes the scene's objects, puts
   the heroes back on the ground and runs any pending completion callback. */
void func_004E5C10(void) {
    s32 i;
    s32 j;

    if (D_002211D0 < 0.5f) {
        func_004494E8(8, 0);
    } else {
        func_004494E8(2, 0);
    }
    func_00489FA0(D_002214D0, 0, 0x12C, 0, 0);
    if (*D_0021DDA4[0] >= 2) {
        func_004E49D0();
    }
    D_0023AB10[0] = D_00237000.fB4;
    func_004E7638();
    func_004E7520();
    func_00463C68();
    D_002211F0 = 0;
    D_002211F4 = 0;
    for (j = 0; j < 4; j++) {
        D_002211E0[j] = 0;
        D_0021EE0C = 0;
    }
    func_004E5590();
    D_0022122C = D_00237000.red;
    D_0022122D = D_00237000.green;
    D_0022122E = D_00237000.blue;
    D_00221230 = D_00237000.near;
    D_00221234 = D_00237000.far;
    D_00221238 = D_00237000.nearIntensity;
    D_0022123C = D_00237000.farIntensity;
    func_004472E0(0);
    D_00237240.scale = 0.62f;
    func_00447BA8();
    for (i = 0; i < D_00237000.count; i++) {
        Object *object = D_00237000.objects[i];
        if (object != 0) {
            object->fAC = 0;
            func_0046BDD0(object);
            D_00237000.objects[i] = 0;
        }
    }
    func_004E55C0(0);
    if (D_0021EDD4[0] == 0) {
        for (i = 0; i < 10; i++) {
            Hero *hero = D_003367B8[i];
            if (hero != 0 && hero->f2EF0 != 0) {
                hero->f14->f3C(hero, 0, 2, 0, 1);
                snap_to_ground(&hero->position, 4.5f);
                hero->f2662 = 0;
                func_005239C8(hero);
                if (D_00237000.move != 0) {
                    snap_to_ground(&D_00237000.position, 2.0f);
                    func_0051FDC0(hero, &D_00237000.position, &D_00237000.turn, 0, 1, 1, 0, 1);
                }
            }
        }
    }
    if (D_0023EE00.tree != 0) {
        *(u16 *)(D_0023EE00.tree + 0x34) &= 0xFFFE;
        if (D_0023EE00.tree != 0) {
            u8 *first = D_0023EE00.tree;
            void *second = D_0023EE00.branch;
            D_0023EE00.tree = 0;
            D_0023EE00.branch = 0;
            func_0048F4C0(first, second, 1);
        }
    }
    func_00489498(0x1E);
    if (D_0021EE10.fn != 0 && D_0023A860[0] == 0 && D_0021EDC4[0] != 2 && D_0021EDC4[0] != 1) {
        D_0021EE10.fn(D_0021EE14);
        D_0021EE10.fn = 0;
        D_0021EE10.arg = 0;
    }
}
