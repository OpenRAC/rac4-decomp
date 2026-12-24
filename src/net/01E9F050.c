/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef enum { MODE_0, MODE_1 } Mode;
typedef struct { s32 v[18]; } Blk48;
typedef struct { s32 v[8]; } Blk32;

typedef struct {
    s32 f0;
    u8 pad4[0x3C];
    s32 f40[2];
    Blk48 f48;
    Blk32 f90;
} Rec;

typedef struct {
    s32 magic;
    u8 name[0x10];
    Mode f14;
    s32 f18;
    u8 pad1C[0x34 - 0x1C];
    s32 f34[2];
    Blk48 f3C;
    Blk32 f84;
} Msg;

extern void *func_0011A518(void *, s32, s32);
extern s32 func_0011D920(s8 *, s8 *, ...);
extern s32 func_01EA0770(void *, void *);
extern s8 D_00195CF8[];
extern Rec *D_00167EFC[];

/* Build the message at msg from the current record and src. */
s32 func_01E9F050(Msg *msg, void *src) {
    s32 a;
    s32 b;
    s32 r;

    func_0011A518(msg, 0, 0xA4);
    msg->magic = 0x020A0068;
    func_0011D920((s8 *)msg + 4, D_00195CF8, 2, 0xA, 0x68);
    msg->f14 = 1;
    msg->f18 = D_00167EFC[0]->f0;
    r = func_01EA0770((u8 *)msg + 0x1C, src);
    if (r != 0) return r;
    a = D_00167EFC[0]->f40[0];
    b = D_00167EFC[0]->f40[1];
    msg->f34[0] = a;
    msg->f34[1] = b;
    __builtin_memcpy(msg->f34, D_00167EFC[0]->f40, 8);
    __builtin_memcpy(&msg->f3C, &D_00167EFC[0]->f48, sizeof(msg->f3C));
    __builtin_memcpy(&msg->f84, &D_00167EFC[0]->f90, sizeof(msg->f84));
    return 0;
}
