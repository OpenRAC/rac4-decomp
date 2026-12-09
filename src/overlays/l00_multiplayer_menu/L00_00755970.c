/* cflags: -mno-split-addresses */
#include "common.h"

s32 D_002215CC = 0;

extern s32 D_0021FDE80[];

extern void func_L00_005C82F0(void);
extern void func_L00_005C54A8(s32 arg0, s32 arg1);
extern void func_L00_005C5550(s32 arg0, s32 arg1, s32 arg2, s8 arg3);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);

typedef struct {
    u8 pad0[0x58];
    void *field58;
} L00_00755970_TypeA;

typedef struct {
    u8 pad0[0x140];
    void (*cb)(void *);
} L00_00755970_TypeB;

/* L00 multiplayer menu init: registers objects, sets menu globals, runs a callback. */
void func_L00_00755970(L00_00755970_TypeA *arg0) {
    s32 a;
    s32 b;

    func_L00_005C82F0();
    func_L00_005C54A8(0x20, 0x10);
    a = func_L00_005C9F50(0x8E3);
    b = func_L00_005C9F50(0x8DF);
    func_L00_005C5550(a, b, func_L00_005C9F50(0x11E9), 0);
    func_L00_005F5068(4, 1, 8, 0, 0);
    D_0021FDE80[0] = 6;
    ((L00_00755970_TypeB *)arg0->field58)->cb(arg0);
    D_002215CC = 5;
}
