#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type4 {
    char pad0[0xC];
    s32 fC;
} Type4;

typedef struct Hero {
    char pad0[0x25CC];
    s32 f25CC;
    char pad25D0[0x2EF4 - 0x25D0];
    s32 f2EF4;
    s32 f2EF8;
} Hero;

typedef struct Vehicle {
    char pad0[0x2B8];
    Hero *driver;
    Hero *passenger;
    char pad2C0[0x324 - 0x2C0];
    Type4 *f324;
    Hero *pending_driver;
    Hero *pending_passenger;
} Vehicle;

typedef struct Type1 {
    char pad0[0x6A];
    u16 f6A;
} Type1;

extern s32 game_state;
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern Hero *hero_pointers[];
s32 func_L00_005A00F8(void);
Vehicle *func_L00_006EF370(Type1 *);
void func_L00_006EF678(Vehicle *, Hero *);
void func_L00_006EFAA0(Vehicle *, Hero *);

// Assign free players to an object's two slots; returns whether any slot is in use
s32 vehicle_assign_seats(Type1 *moby, s32 arg1, s32 arg2) {
    s32 i;
    Hero *hero;
    Vehicle *vehicle;
    Type4 *info;
    s32 mode;

    if (func_L00_005A00F8() || game_state) {
        moby->f6A = 0;
        return 0;
    }
    hero = hero_pointers[0];
    i = 0;
    while (i < 10) {
        if (hero && (hero->f25CC == 0x71 || hero->f25CC == 0x63)) {
            moby->f6A = 0;
            return 0;
        }
        i++;
        hero = hero_pointers[i];
    }
    if (moby->f6A < 6) {
        return 0;
    }
    vehicle = func_L00_006EF370(moby);
    mode = multiplayer_match_mode;
    if (!vehicle) {
        return 0;
    }
    info = vehicle->f324;
    if (mode == 1) {
        return vehicle->driver != 0;
    }
    if (mode == 0 && coop_campaign_active == 0 && vehicle->driver) {
        return 1;
    }
    if (mode == 0 && coop_campaign_active == 1 && vehicle->driver && (vehicle->passenger || !(info->fC & 0x100000))) {
        return 1;
    }
    hero = hero_pointers[0];
    i = 0;
    while (i < 10) {
        if (hero && !hero->f2EF4 && !hero->f2EF8) {
            if (arg2) {
                arg2 = 0;
            } else if (!vehicle->driver) {
                vehicle->pending_driver = hero;
                func_L00_006EFAA0(vehicle, hero);
            } else if (!arg1 && !(info->fC & 0x100000) && !vehicle->passenger) {
                vehicle->pending_passenger = hero;
                func_L00_006EF678(vehicle, hero);
            }
        }
        i++;
        hero = hero_pointers[i];
    }
    if (!vehicle->driver && !vehicle->passenger && !vehicle->pending_driver && !vehicle->pending_passenger) {
        goto tail;
    }
    return 1;
tail:
    return moby->f6A >= 6;
}
