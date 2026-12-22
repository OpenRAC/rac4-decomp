/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u32 sec;
    u32 usec;
} DmeTime;

typedef struct {
    u8 raw[8];
} Time8;

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(s32, s32, u8 *);
} Cb18;

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} Cfg84;

typedef struct {
    u8 pad0[0x20];
    s32 f20;
} Cfg20;

extern Cfg84 *D_00167F40;
extern Cb18 *D_001681A0;
extern Cfg20 *D_00167EFC;

extern s32 func_01EA02C8(DmeTime *);
extern s32 func_01EA8BD0(DmeTime, DmeTime);
extern void func_01EA0828(u8 *, s32, DmeTime, s32);

s32 func_01EA5840(u8 *a0, s32 a1, s32 a2, u8 *a3) {
    DmeTime t0[2];
    DmeTime t1;
    s32 s2 = 0;

    if (a0 == 0) {
        return -1;
    }
    *(Time8 *)&t0[0] = *(Time8 *)(a3 + 4);
    func_01EA02C8(&t1);
    if (D_00167F40 != 0) {
        s2 = D_00167F40->f84;
    }
    if (func_01EA8BD0(t0[0], t1) == 0 || a3[1] != *(u32 *)(a0 + 0x404)) {
        if (D_001681A0 != 0) {
            if (*(s32 *)(a0 + 0x468) == 2) {
                D_001681A0->f18(-1, a3[1], a3 + 0xC);
            } else {
                s32 id = *(s32 *)(a0 + 0x470);
                D_001681A0->f18(id & 0x7FFFFFFF, a3[1], a3 + 0xC);
            }
        }
    }
    func_01EA0828(a0, a3[1], t0[0], D_00167EFC->f20 != 0 ? D_00167EFC->f20 : s2);
    return 0x4C;
}
