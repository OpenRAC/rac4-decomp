#include "common.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x140];
    void (*f140)(Moby *);
} VTable;

struct Moby {
    u8 pad0[0x58];
    VTable *f58;
    u8 pad5C[0x218];
    u8 f274;
};

typedef struct {
    u8 pad0[0x218];
    s32 f218;
    u8 pad21C[0x34];
    u8 f250;
} Game;

extern void func_L00_00707A98(void);
extern void func_0015F0D0(void);
extern void func_00161AE8(void);
extern void func_00161A98(s32);
extern void func_00162760(s32);
extern void func_0045CA60(s32, s32, s32);
extern Game D_00172160;
extern u8 *D_0021DFE8;
extern s32 D_001DFBE0[];
extern void *D_0021DDD8;
extern u8 D_001EE600[];
s32 D_0021DD30 = 0;
extern s32 D_0021DB4C;

void func_L00_00730A08(Moby *m) {
    s32 t;
    s32 i;
    s32 j;
    s32 c;

    m->f274 = 1;
    func_L00_00707A98();
    if (D_00172160.f250 != 0) {
        D_0021DFE8[0x10E] = 7;
        *(s32 *)(D_0021DFE8 + 0x1A0) = D_00172160.f218;
        func_0015F0D0();
    }
    D_001DFBE0[0] = 0;
    m->f58->f140(m);
    D_0021DDD8 = D_001EE600;
    D_0021DFE8[0x1A8] = D_0021DFE8[0x1A6];
    t = D_0021DD30;
    func_00161AE8();
    func_00161A98(0);
    if ((u32)(D_0021DFE8[0x1A9] - 2) >= 3) {
        func_00162760(0);
    }
    func_0045CA60(t, 0, -1);
    for (i = 0; i < 16 && D_0021DFE8 != 0; i++) {
        D_0021DB4C ^= D_0021DFE8[i];
        for (j = 7; j >= 0; j--) {
            D_0021DB4C = (D_0021DB4C & 1) ? (D_0021DB4C >> 1) ^ 0xEDB88320 : D_0021DB4C >> 1;
        }
    }
}
