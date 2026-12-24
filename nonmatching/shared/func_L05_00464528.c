/* Not matching yet: BYTES 108/608 (tools/try_func.py func_L05_00464528 --diff). Not part of the build. */
/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 -mno-split-addresses */
#include "common.h"
#include "vu0.h"

typedef struct { u8 pad0[0x14]; s32 f14; } Info;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x266D];
    u8 f266D;
    u8 pad266E[0x2EF0 - 0x266E];
    Moby *f2EF0;
    u8 pad2EF4[0x2F04 - 0x2EF4];
    f32 f2F04;
    f32 f2F08;
    f32 f2F0C;
    u8 pad2F10[0x2F28 - 0x2F10];
    Info *f2F28;
} Hero;
typedef union { vu0_q q; struct { f32 x, y, z, w; } f; } Vec;
typedef struct {
    u8 pad0[0x1F0];
    vu0_q f1F0;
    vu0_q f200;
    u8 pad210[0x250 - 0x210];
    Vec f250;
    u8 pad260[0x2B8 - 0x260];
    Hero *f2B8;
    Hero *f2BC;
    u8 pad2C0[0x2D8 - 0x2C0];
    s32 f2D8;
    u8 pad2DC[0x2E0 - 0x2DC];
    u8 f2E0;
    u8 pad2E1[0x2F0 - 0x2E1];
    f32 f2F0;
} Vehicle;
typedef struct {
    u8 pad0[0x170];
    Vehicle *f170;
    u8 pad174[0x2A0 - 0x174];
    vu0_q f2A0;
} Pvars;
struct Moby {
    u8 pad0[0x10];
    union { vu0_q q; struct { f32 x, y, z; } f; } u10;
    u8 pad20[0xAC - 0x20];
    Pvars *fAC;
    u8 padB0[0xF0 - 0xB0];
    vu0_q fF0;
};

extern void func_L01_006B31B0(Moby *);
extern void func_L01_006B3270(Moby *);
extern void func_L05_00466298(Moby *);
extern void func_L05_00466058(Moby *);
extern void func_L04_00661558(Vehicle *, f32);
extern s32 D_0021E694_[];
#define D_0021E694 (D_0021E694_[0])
extern s32 D_0021DE10_[];
#define D_0021DE10 (D_0021DE10_[0])

// Moves a ridden vehicle and carries its riders' mobys along.
void func_L05_00464528(Moby *moby) {
    Pvars *pvars = moby->fAC;
    Vehicle *vehicle;
    Hero *hero;
    f32 len;
    s32 ok;

    vehicle = pvars->f170;
    func_L01_006B31B0(moby);
    hero = vehicle->f2B8;
    if (hero != 0 && (hero->f266D != 0 || (hero->f2F28 != 0 && (hero->f2F28->f14 & 4)))) {
        func_L05_00466298(moby);
    } else {
        func_L05_00466058(moby);
    }
    {
        vu0_q v = pvars->f2A0;
        vu0_q scratch[2];
        vu0_q sum;
        sum = vu0_sum_xyz(vu0_square(v), vu0_ones());
        vehicle->f250.q = v;
        scratch[1] = vu0_sqrt_x(&scratch[0], sum);
        len = vu0_read_x(scratch[1]);
    }
    vehicle->f2F0 = len;
    ok = vehicle->f2E0 == 0 && vehicle->f250.f.z == 0.0f && len < 0.0016666668f;
    if (ok) {
        vehicle->f2F0 = 0.0f;
    }
    if (D_0021E694 == 1) {
        vehicle->f2E0 = 0;
    }
    if (D_0021DE10 == 14 || D_0021DE10 == 34) {
        func_L04_00661558(vehicle, 100.0f);
    } else {
        func_L04_00661558(vehicle, 50.0f);
    }
    if (vehicle->f2B8 != 0) {
        vehicle->f2B8->f2EF0->u10.q = moby->u10.q;
        vehicle->f2B8->f2EF0->fF0 = moby->fF0;
    }
    if (vehicle->f2BC != 0) {
        vehicle->f2BC->f2EF0->u10.q = moby->u10.q;
        vehicle->f2BC->f2EF0->fF0 = moby->fF0;
    }
    if (vehicle->f2D8 & 4) {
        if (vehicle->f2B8 != 0 && vehicle->f2B8->f266D != 0) {
            vehicle->f2B8->f2F04 = moby->u10.f.x;
            vehicle->f2B8->f2F08 = moby->u10.f.y;
            vehicle->f2B8->f2F0C = moby->u10.f.z;
        }
        if (vehicle->f2BC != 0 && vehicle->f2BC->f266D != 0) {
            vehicle->f2BC->f2F04 = moby->u10.f.x;
            vehicle->f2BC->f2F08 = moby->u10.f.y;
            vehicle->f2BC->f2F0C = moby->u10.f.z;
        }
        vehicle->f1F0 = moby->u10.q;
        vehicle->f200 = moby->fF0;
    }
    func_L01_006B3270(moby);
}
