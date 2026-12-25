#include "common.h"
#include "names/pal/level_01.h"

typedef struct Type4 {
    char pad0[0xC];
    s32 fC;
} Type4;

typedef struct Type3 {
    char pad0[0x25CC];
    s32 f25CC;
    char pad25D0[0x2EF4 - 0x25D0];
    s32 f2EF4;
    s32 f2EF8;
} Type3;

typedef struct Type2 {
    char pad0[0x2B8];
    Type3 *driver;
    Type3 *passenger;
    char pad2C0[0x324 - 0x2C0];
    Type4 *f324;
    Type3 *pending_driver;
    Type3 *pending_passenger;
} Type2;

typedef struct Type1 {
    char pad0[0x6A];
    u16 f6A;
} Type1;

extern s32 D_0021DE3C;
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;
#include "pal/player_slots.h"
s32 func_L00_005A1078(void);
Type2 *func_0053E038(Type1 *);
void func_0053E158(Type2 *, Type3 *);
void func_0053E580(Type2 *, Type3 *);

s32 func_L01_006B8CC0(Type1 *moby, s32 arg1, s32 arg2) {
    s32 i;
    Type3 *hero;
    Type2 *vehicle;
    Type4 *info;
    s32 mode;

    if (func_L00_005A1078() || D_0021DE3C) {
        moby->f6A = 0;
        return 0;
    }
    hero = (Type3 *)hero_pointers[0];
    i = 0;
    while (i < 10) {
        if (hero && (hero->f25CC == 0x71 || hero->f25CC == 0x63)) {
            moby->f6A = 0;
            return 0;
        }
        i++;
        hero = (Type3 *)hero_pointers[i];
    }
    if (moby->f6A < 0x5) {
        return 0;
    }
    vehicle = func_0053E038(moby);
    mode = D_0021E8A4;
    if (!vehicle) {
        return 0;
    }
    info = vehicle->f324;
    if (mode == 1) {
        return vehicle->driver != 0;
    }
    if (mode == 0 && D_0021E8A8 == 0 && vehicle->driver) {
        return 1;
    }
    if (mode == 0 && D_0021E8A8 == 1 && vehicle->driver && (vehicle->passenger || !(info->fC & 0x100000))) {
        return 1;
    }
    hero = (Type3 *)hero_pointers[0];
    i = 0;
    while (i < 10) {
        if (hero && !hero->f2EF4 && !hero->f2EF8) {
            if (arg2) {
                arg2 = 0;
            } else if (!vehicle->driver) {
                vehicle->pending_driver = hero;
                func_0053E580(vehicle, hero);
            } else if (!arg1 && !(info->fC & 0x100000) && !vehicle->passenger) {
                vehicle->pending_passenger = hero;
                func_0053E158(vehicle, hero);
            }
        }
        i++;
        hero = (Type3 *)hero_pointers[i];
    }
    if (!vehicle->driver && !vehicle->passenger && !vehicle->pending_driver && !vehicle->pending_passenger) {
        goto tail;
    }
    return 1;
tail:
    return moby->f6A >= 0x5;
}
