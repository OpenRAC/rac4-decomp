#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x288];
    u8 x288;
    u8 pad289[0x5F0 - 0x289];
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

extern void sound_play_moby(s32, s32, void *);
extern u128 func_L01_0045B2F8(Moby *);
extern void func_L01_0045AD58(Moby *, s32, u128, u128 *, u128 *, s32, f32, f32);
extern void *func_L01_004289F0(f32, u128 *, u128 *, Moby *, s32, Info *, s32, u32, f32);
extern void func_L01_00428BB0(void *, s32);
extern void func_L01_00428BF0(void *, s32);
extern void func_L01_00441588(s32, u128, u128 *, s32, u32, u32, f32, f32, f32);

/* Plays sounds chosen by the moby class and fires a shot with about 3 degrees of spread at the
   aim position; on success sets up the shot and its beam effect. Damage comes from pvars +0x288. */
void func_L01_0045A518(Moby *moby) {
    Vars *pvars = moby->xAC;
    u128 a[1];
    u128 b[1];
    Info c;
    void *shot;

    if (moby->xBC == 0x26D1 || moby->xBC == 0x26D7) {
        sound_play_moby(0xD, 0, moby);
    }
    if (moby->xBC == 0x26CF || moby->xBC == 0x26D3) {
        sound_play_moby(0xC, 0, moby);
    } else {
        sound_play_moby(5, 0, moby);
    }
    func_L01_0045AD58(moby, 0, func_L01_0045B2F8(moby), a, b, 0, 0.052359879f, 0.052359879f);
    c.x0 = 0x80000000;
    shot = func_L01_004289F0(1.6f, a, b, moby, 1, &c, -1, 0xFFFFFFFF, (f32)pvars->x288);
    if (shot != 0) {
        func_L01_00428BB0(shot, 3);
        func_L01_00428BF0(shot, 0x168);
        func_L01_00441588(pvars->x5F0, a[0], b, -1, 0x84304080, 0x84304080, 0.5f, 1.0f, 1.25f);
    }
}
