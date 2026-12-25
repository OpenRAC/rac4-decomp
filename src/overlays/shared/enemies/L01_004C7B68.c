#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f00[0x408];
    u8 f408;
} TypeB;

typedef struct {
    u8 f00[0x20];
    u8 f20;
    u8 f21[0x10];
    u8 f31;
    u8 f32[2];
    u16 f34;
    u8 f36[0x76];
    TypeB *fAC;
} TypeA;

extern void func_00591BD8(TypeA *o, u8 state, s32 type);
extern s32 func_L01_0056CDB0(u8 *object);
extern void func_L01_0056E7F8(void *arg0);
extern void moby_pool_release(void *);
extern void func_L01_005A8928(u8 *obj);

/* Takes the drone out of play: releases its links and puts it in state 15. A drone without the
   respawn byte at +0x408 is removed; otherwise, when the second argument is zero, it is hidden
   with state 0xFD. */
void func_L01_004C7B68(TypeA *moby, s32 keep_visible) {
    TypeB *vars;

    vars = moby->fAC;
    func_L01_0056CDB0((u8 *)moby);
    func_L01_0056E7F8(moby);
    func_L01_005A8928((u8 *)moby);
    func_00591BD8(moby, 0xF, 7);
    if (vars->f408 == 0) {
        moby_pool_release(moby);
        return;
    }
    if (keep_visible == 0) {
        moby->f20 = 0xFD;
        moby->f31 = 0;
        moby->f34 |= 3;
    }
}
