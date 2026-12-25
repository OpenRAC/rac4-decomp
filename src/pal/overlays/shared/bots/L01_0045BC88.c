#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x288];
    u8 x288;
    u8 x289;
    u8 x28A;
    u8 pad28B[0x5F0 - 0x28B];
    s32 x5F0;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *xAC;
    u8 padB0[0xBC - 0xB0];
    s16 xBC;
} Moby;

typedef struct {
    u32 x0;
    u8 pad4[0xC];
} Info;

extern void func_004E2EF0(s32, s32, void *);
extern u128 func_L01_0045C5D8(Moby *);
extern void func_L01_0045C038(Moby *, s32, u128, u128 *, u128 *, s32, f32, f32);
extern void *func_L01_00429658(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void func_L01_00429818(void *, s32);
extern void func_L01_00429858(void *, s32);
extern void func_L01_004425F0(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Plays sounds chosen by the moby class and fires a shot with a wider spread (about 10 and 30
   degrees) at the aim position, with its beam effect. Damage comes from pvars +0x28A. */
void func_L01_0045BC88(Moby *moby) {
    Vars *pvars = moby->xAC;
    u128 a[1];
    u128 b[1];
    Info c;
    void *shot;

    if (moby->xBC == 0x26D1 || moby->xBC == 0x26D7) {
        func_004E2EF0(0xF, 0, moby);
    }
    if (moby->xBC == 0x26CF || moby->xBC == 0x26D3) {
        func_004E2EF0(0xE, 0, moby);
    } else {
        func_004E2EF0(6, 0, moby);
    }
    func_L01_0045C038(moby, 2, func_L01_0045C5D8(moby), a, b, 0, 0.17453292f, 0.52359879f);
    c.x0 = 0x80000000;
    shot = func_L01_00429658(16.0f, a, b, moby, 1, &c, -1, 0xFFFFFFFF, (f32)pvars->x28A);
    if (shot != 0) {
        func_L01_00429818(shot, 4);
        func_L01_00429858(shot, 0x53);
        func_L01_004425F0(pvars->x5F0, a[0], b, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
