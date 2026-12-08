#include "common.h"

extern char *func_0011A9EC(char *, char *);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED4D98(u8 *obj, s32 arg1, s32 arg2);
extern s32 func_1ED5220(void *, void *, s32);
extern void func_0015CDB8(void);
extern void func_0015CEA8(void);
extern u16 D_002217E0[];
extern u8 *D_002233A4;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    s32 f2C;
} Type1;

typedef struct {
    u16 f0;
    u8 pad2[0x13];
    char f15[0x13];
    s32 f28;
    s32 f2C;
    s32 f30;
} Type2;

typedef struct {
    s32 f0;
    u8 pad4[0x2C];
    u8 f30;
    u8 pad31[0x3D7];
    u8 f408;
    u8 pad409[7];
    u8 f410;
    u8 pad411[3];
    s32 f414;
    u8 pad418[4];
    s32 f41C;
} Type3;

/* C adapted from rac3-decomp func_L39_006D0DD0 */
/* Starts a session request when the slot is ready and returns 0 on failure. */
s32 func_L00_00769DE0(u8 *arg0)
{
    Type3 *p = (Type3 *)arg0;
    s32 r = 1;
    Type1 a;
    Type2 b;

    if (p->f408 != 0) {
        char *name = *(char **)(D_002233A4 + 0x64);

        p->f410 = 1;
        if (p->f30 != 0) {
            a.f0 = D_002217E0[0];
            func_0011A9EC(a.f15, name);
            a.f28 = 1;
            a.f2C = p->f41C;
            p->f414 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            func_0015B548(func_1ED5220(&a, func_0015CDB8, 0));
            if (func_0015B558() != 0) {
                r = 0;
            }
        } else {
            b.f0 = D_002217E0[0];
            func_0011A9EC(b.f15, name);
            b.f2C = 1;
            b.f28 = p->f0;
            b.f30 = p->f41C;
            p->f414 = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            func_0015B548(func_01ED4D98((u8 *)&b, (s32)func_0015CEA8, 0));
            if (func_0015B558() != 0) {
                r = 0;
            }
        }
    }

    return r;
}
