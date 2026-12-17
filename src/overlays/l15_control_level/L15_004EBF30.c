#include "common.h"

typedef struct Score {
    s32 f0;
    s32 time;
    u8 f8;
    u8 x9;
    u8 xA;
    u8 fB;
} Score;

typedef struct Progress {
    Score scores[64];
    s32 tail;
} Progress;

typedef struct Vars {
    s32 x0;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x8B];
    Vars *vars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern u8 *D_00222694;
extern s32 D_0021DE10;
extern s32 D_0021EA98;
extern s32 D_0021DF64;
extern s32 D_0021E7B4;
extern s32 D_0021DDB4;
extern s32 D_0021E6C4;
extern u8 D_0021DD2C;
extern Progress D_001F87F0[];
extern s32 D_0023FF40[];

extern void func_L15_004EC258(Moby *);
extern void func_0046B4C0(void);
extern void func_0046A360(void);
extern void func_00473A88(void *, s32, s32);
extern s32 func_0044B080(f32);
extern void func_0045C850(void *, s32);
extern s32 func_0045C990(void *);
extern void func_0047F568(s32, s32, s32, s32, s32);
extern void func_0045C598(s32, s32, void (*)());
extern void func_L15_004EC280();
extern void func_L01_005D73D0(s32, s32);

static inline s32 first_time(Moby *m) {
    s32 f = m->xBE;

    if ((f ^ 1) & 1) {
        m->xBE = f | 1;
        return 1;
    }
    return 0;
}

void func_L15_004EBF30(Moby *m) {
    Vars *v;
    s32 n;

    if (m->x20 == 0) {
        func_L15_004EC258(m);
    }
    v = m->vars;
    switch (m->x20) {
    case 1:
        if (!((D_00222694 + (v->x0 << 8))[0xBE] & 4)) {
            break;
        }
        func_0046B4C0();
        if (D_001F87F0[(D_0021DE10 - 1) % 20].scores[D_0021EA98].x9 < 0xFF) {
            D_001F87F0[(D_0021DE10 - 1) % 20].scores[D_0021EA98].x9++;
        }
        n = D_0021DF64 + 1;
        if (D_001F87F0[(D_0021DE10 - 1) % 20].scores[D_0021EA98].xA < n) {
            D_001F87F0[(D_0021DE10 - 1) % 20].scores[D_0021EA98].xA = n;
        }
        func_0046A360();
        func_00473A88(m, 2, -1);
        D_0021E7B4 = 1;
        break;
    case 2:
        if (func_0044B080(0.033333335f) != 0) {
            func_00473A88(m, 3, -1);
        }
        break;
    case 3:
        if (first_time(m)) {
            func_0045C850(D_0023FF40, 0x15);
        }
        if (func_0045C990(D_0023FF40) == 0) {
            func_00473A88(m, 4, -1);
        }
        break;
    case 4:
        if (first_time(m)) {
            func_0047F568(9, 1, 0, 0, 0);
        }
        if (D_0021DDB4 != 9 && D_0021E6C4 != 9) {
            func_00473A88(m, 5, -1);
        }
        break;
    case 5:
        if (first_time(m)) {
            func_0045C850(D_0023FF40, 0x16);
        }
        if (func_0045C990(D_0023FF40) == 0) {
            func_00473A88(m, 6, -1);
        }
        break;
    case 6:
        if (D_0021DDB4 == 0 && D_0021E6C4 == -2 && D_0021DD2C == 0) {
            func_0045C598(0x582, 3, func_L15_004EC280);
        }
        break;
    case 7:
        if (D_0021DDB4 == 0 && D_0021E6C4 == -2 && D_0021DD2C == 0) {
            func_L01_005D73D0(0, 8);
        }
        break;
    }
}
