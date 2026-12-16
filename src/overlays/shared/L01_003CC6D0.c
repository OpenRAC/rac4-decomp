/* cflags: -G8 */
#include "common.h"

typedef int vu0_q __attribute__((mode(TI)));

typedef struct {
    u8 pad0[4];
    s32 zone;
    u8 id;
    u8 pad9[0x4E - 9];
    u8 inside;
} Ctx;

typedef struct {
    u8 pad0[0x20];
    u8 mode;
    u8 pad21[0xAC - 0x21];
    Ctx *ctx;
} Moby;

s32 D_00220B78 = 0;
extern s32 D_00220B74;
extern s32 D_00269940[];
extern s32 D_0021DDB8;
extern s32 D_0022045C;
typedef struct {
    vu0_q pos;
    u8 pad10[0x390 - 0x10];
    u8 path[1];
} Track;

extern Track D_00230280;
extern s32 func_L01_003CC830(Moby *, Ctx *);
extern void func_00473A88(void *, s32, s32);
extern void func_L00_0068CCE0(vu0_q, void *);
extern void func_L00_0068D170(void);
extern void func_L00_0068D478(void);

void func_L01_003CC6D0(Moby *m)
{
    Ctx *c = m->ctx;

    if (m->mode == 0 && func_L01_003CC830(m, c) == 0) {
        return;
    }
    switch (m->mode) {
    case 1:
        if (D_00269940[0] != c->zone) {
            func_00473A88(m, 2, -1);
            return;
        }
        D_00220B74 = D_0021DDB8;
        if (D_0022045C >= 0) {
            D_0022045C = c->id;
        }
        if (c->inside == 0 && D_00220B78 == 0) {
            return;
        }
        func_L00_0068CCE0(D_00230280.pos, D_00230280.path);
        func_L00_0068D170();
        func_L00_0068D478();
        return;
    case 2:
        if (D_00269940[0] == c->zone) {
            func_L01_003CC830(m, c);
            func_00473A88(m, 1, -1);
            if (D_0022045C >= 0) {
                D_0022045C = c->id;
            }
            D_00220B74 = D_0021DDB8;
        } else if (D_00220B74 != D_0021DDB8 && D_0022045C >= 0) {
            D_0022045C = 0;
        }
        return;
    }
}
