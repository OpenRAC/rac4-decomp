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

extern void func_L00_0070B858(void);
extern void func_0015F0E0(void);
extern void func_00161AF8(void);
extern void func_00161AA8(s32);
extern void func_00162768(s32);
extern void func_0045D258(s32, s32, s32);
extern Game D_001721E0;
extern u8 *D_L00_0021E070;
extern s32 D_001DFC60[];
extern void *D_0021DE60;
extern u8 D_001EE680[];
s32 D_0021DDB8 = 0;
extern s32 D_0021DBCC;

void func_L00_00734F80(Moby *m) {
    s32 t;
    s32 i;
    s32 j;
    s32 c;

    m->f274 = 1;
    func_L00_0070B858();
    if (D_001721E0.f250 != 0) {
        D_L00_0021E070[0x10E] = 7;
        *(s32 *)(D_L00_0021E070 + 0x1A0) = D_001721E0.f218;
        func_0015F0E0();
    }
    D_001DFC60[0] = 0;
    m->f58->f140(m);
    D_0021DE60 = D_001EE680;
    D_L00_0021E070[0x1A8] = D_L00_0021E070[0x1A6];
    t = D_0021DDB8;
    func_00161AF8();
    func_00161AA8(0);
    if ((u32)(D_L00_0021E070[0x1A9] - 2) >= 3) {
        func_00162768(0);
    }
    func_0045D258(t, 0, -1);
    for (i = 0; i < 16 && D_L00_0021E070 != 0; i++) {
        D_0021DBCC ^= D_L00_0021E070[i];
        for (j = 7; j >= 0; j--) {
            D_0021DBCC = (D_0021DBCC & 1) ? (D_0021DBCC >> 1) ^ 0xEDB88320 : D_0021DBCC >> 1;
        }
    }
}
