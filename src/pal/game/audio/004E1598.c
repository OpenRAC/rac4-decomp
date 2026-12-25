#include "common.h"
#include "names/pal/core.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct Snd {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    u8 pad18[0x30];
    s32 x48;
    s32 x4C;
} Snd;

typedef struct Cfg {
    u8 pad0[8];
    s32 x8;
} Cfg;

typedef struct Rev {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
} Rev;

extern u128 D_001D22D0[4];
extern Snd D_001D2280;
extern Cfg D_00171DB8;

extern void func_00157D70(s32 a);
extern void func_001586B8(s32 a);
extern void snd_queue_command_64(s32 a);
extern void snd_queue_command_4e(s32 a, s32 b, s32 c);
extern void func_004E1440(void);
extern void func_00158608(s32 a, s32 b);
extern void func_00158640(s32 a, Rev *r);
extern void func_004E34C8(void);

// Sound setup: clears four 16-byte entries at D_001D22D0, two words of
// D_001D2280 and, in each of 0x34 blocks of 0x80 bytes from D_001D2280, the
// word at +0x2C0 and the byte at +0x2D0; then makes its setup calls,
// starting with func_00157D70(2).
void func_004E1598(void) {
    Rev r;
    s32 i;
    u8 *p;

    for (i = 0; i < 4; i++) {
        D_001D22D0[i] = 0;
    }
    D_001D2280.x48 = 0;
    D_001D2280.x4C = 0;
    p = (u8 *)&D_001D2280;
    for (i = 0; i < 0x34; i++) {
        *(s32 *)(p + 0x2C0) = 0;
        p[0x2D0] = 0;
        p += 0x80;
    }
    func_00157D70(2);
    func_001586B8(D_00171DB8.x8 == 0);
    snd_queue_command_64(1);
    snd_queue_command_4e(1, 0x18, 0x2F);
    snd_queue_command_4e(2, 0x18, 0x2F);
    snd_queue_command_4e(4, 0x18, 0x2F);
    snd_queue_command_4e(5, 0x18, 0x2F);
    snd_queue_command_4e(6, 0x18, 0x2F);
    snd_queue_command_4e(7, 0x18, 0x2F);
    func_004E1440();
    func_00158608(0, D_001D2280.x0);
    func_00158608(1, D_001D2280.x4);
    func_00158608(2, D_001D2280.x8);
    func_00158608(3, D_001D2280.xC);
    func_00158608(4, D_001D2280.x10);
    func_00158608(5, D_001D2280.x14);
    func_00158608(6, D_001D2280.x8);
    func_00158608(7, D_001D2280.x8);
    r.x0 = 6;
    r.x4 = 0x3B;
    r.x8 = 0x6666;
    r.xC = 0x8000;
    r.x10 = 0x8000;
    func_00158640(0, &r);
    r.x0 = 7;
    r.x4 = 0x3B;
    r.x8 = 0x8CCC;
    r.xC = 0x8000;
    r.x10 = 0x8000;
    func_00158640(1, &r);
    func_004E34C8();
}
