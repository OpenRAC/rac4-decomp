#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x4CC - 0x8];
    f32 f4CC[10];
    u8 pad4F4[0x64C - 0x4F4];
    u8 f64C[10];
} GameState547670;

typedef struct {
    u8 pad0[0xFA];
    u8 fFA[10];
    u8 f104[10];
    u8 pad10E[0x1A9 - 0x10E];
    u8 f1A9;
} Lobby547670;

typedef struct {
    u8 pad0[0x19];
    u8 f19;
    u8 f1A;
    u8 pad1B[2];
    u8 f1D;
    u8 pad1E[4];
    s8 f22;
    u8 pad23[0xF];
    s8 f32;
} Rules547670;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} Sub172963;

typedef struct {
    u8 pad0[3];
    Sub172963 items[10];
    u8 teams[10];
} Extra547670;

typedef struct {
    u8 pad0[0x2F14];
    s32 f2F14;
} Player547670;

extern GameState547670 D_00354630;
extern Lobby547670 *D_0021DFE8;
extern Rules547670 *D_0021DFF0;
extern s32 D_00172378[];
extern Extra547670 D_00172960;
extern Player547670 *D_003367B8[];

extern void func_00496FE0(s32);
extern void func_00496FC0(s32, s32);
extern s32 func_00546BC0(s32);
extern s32 func_00512748(Player547670 *);

void func_00547670(void) {
    u8 mode = D_0021DFE8->f1A9;

    if (D_00354630.f0 == -1) {
        func_00496FE0(-1);
    } else {
        s32 rem = D_00354630.f0 - (D_00172378[0] - D_00354630.f4);
        if (rem < 0) {
            rem = 0;
        }
        func_00496FE0(rem);
    }

    if (D_0021DFF0->f1D != 0 || mode == 3) {
        if (D_0021DFF0->f22 != 0) {
            s32 i;
            for (i = 0; i < 10; i++) {
                f32 sum = 0.0f;
                s32 j;
                for (j = 0; j < 10; j++) {
                    if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                        (D_00172960.items[j].f0 != 0 && D_00172960.teams[j] == i)) {
                        sum += D_00354630.f4CC[j];
                    }
                }
                func_00496FC0(i, (s32)sum);
            }
        } else {
            s32 i;
            for (i = 0; i < 10; i++) {
                if (D_0021DFE8->f104[i] != 0xFF && D_003367B8[i] != NULL) {
                    func_00496FC0(D_003367B8[i]->f2F14, (s32)D_00354630.f4CC[i]);
                }
            }
        }
    } else if (D_0021DFF0->f19 != 0 || mode == 2 || mode == 4) {
        if (D_0021DFF0->f22 != 0 && D_0021DFF0->f32 == 0) {
            s32 i;
            for (i = 0; i < 10; i++) {
                s32 sum = 0;
                s32 j;
                for (j = 0; j < 10; j++) {
                    if ((D_0021DFE8->f104[j] != 0xFF && D_0021DFE8->fFA[j] == i) ||
                        (D_00172960.items[j].f0 != 0 && D_00172960.teams[j] == i)) {
                        sum += func_00546BC0(j);
                    }
                }
                func_00496FC0(i, sum);
            }
        } else {
            s32 i;
            for (i = 0; i < 10; i++) {
                if (D_0021DFE8->f104[i] != 0xFF && D_003367B8[i] != NULL) {
                    func_00496FC0(func_00512748(D_003367B8[i]), func_00546BC0(i));
                }
            }
        }
    } else if (D_0021DFF0->f1A != 0 || mode == 1) {
        s32 i;
        for (i = 0; i < 10; i++) {
            func_00496FC0(i, D_00354630.f64C[i]);
        }
    }
}
