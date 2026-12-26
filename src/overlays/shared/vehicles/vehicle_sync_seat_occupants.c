#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type4 {
    char pad0[0x14];
    s32 f14;
} Type4;

typedef struct Type3 {
    char pad0[0x3BA];
    s16 f3BA;
    char pad3BC[0x25CC - 0x3BC];
    s32 f25CC;
    char pad25D0[0x266D - 0x25D0];
    u8 f266D;
    char pad266E[0x2F28 - 0x266E];
    Type4 *f2F28;
} Type3;

typedef struct Type2 Type2;
struct Type2 {
    char pad0[0xA8];
    void (*fA8)(Type2 *);
    char padAC[0xBC - 0xAC];
    s16 fBC;
};

typedef struct Vehicle {
    char pad0[0x2B0];
    Type2 *moby;
    char pad2B4[4];
    Type3 *driver;
    Type3 *passenger;
    char pad2C0[0x2FC - 0x2C0];
    u8 driver_seated;
    u8 passenger_seated;
    char pad2FE[0x328 - 0x2FE];
    Type3 *pending_driver;
    Type3 *pending_passenger;
} Vehicle;

extern s32 game_state;
s32 func_L00_005A00F8(void);
void (**func_L00_005DEBD0(s32, s32, s32))(Type2 *);
s32 func_L00_006D2920(Type3 *);
void func_L00_006EF678(Vehicle *, Type3 *);
void func_L00_006EF830(Vehicle *, Type3 *, s32, s32);
void func_L00_006EFAA0(Vehicle *, Type3 *);
void func_L00_006EFD20(Vehicle *, Type3 *, s32, s32);
u8 hero_state_is_vehicle_seat(Type3 *);

// Update two player slots' states, blocked when any player is in state 0x71 or 0x63
void vehicle_sync_seat_occupants(Vehicle *arg0) {
    s32 flag = 0;
    Type3 *p;

    if (func_L00_005A00F8() || game_state == 1
        || (arg0->driver && arg0->driver->f25CC == 0x71)
        || (arg0->pending_driver && arg0->pending_driver->f25CC == 0x71)
        || (arg0->passenger && arg0->passenger->f25CC == 0x71)
        || (arg0->pending_passenger && arg0->pending_passenger->f25CC == 0x71)
        || (arg0->driver && arg0->driver->f25CC == 0x63)
        || (arg0->pending_driver && arg0->pending_driver->f25CC == 0x63)
        || (arg0->passenger && arg0->passenger->f25CC == 0x63)
        || (arg0->pending_passenger && arg0->pending_passenger->f25CC == 0x63)) {
        flag = 1;
    }

    if (arg0->driver == NULL) {
        arg0->driver_seated = 0;
        if (arg0->pending_driver != NULL && !flag) {
            func_L00_006EFAA0(arg0, arg0->pending_driver);
            if (arg0->moby->fBC == 0x2054) {
                (*func_L00_005DEBD0(0x2054, 0, 4))(arg0->moby);
            }
        }
    } else {
        if (flag) {
            arg0->driver_seated = 0;
        } else {
            arg0->driver_seated = hero_state_is_vehicle_seat(arg0->driver);
        }
        if (flag || !arg0->driver_seated) {
            func_L00_006EFD20(arg0, arg0->driver, 0, 1);
            arg0->moby->fA8(arg0->moby);
        } else {
            p = arg0->driver;
            if (!p->f266D && (!(p->f2F28->f14 & 4) || !func_L00_006D2920(p))) {
                arg0->driver->f3BA = 2;
            }
        }
    }

    if (arg0->passenger == NULL) {
        arg0->passenger_seated = 0;
        if (arg0->pending_passenger != NULL && !flag) {
            func_L00_006EF678(arg0, arg0->pending_passenger);
        }
    } else {
        if (flag) {
            arg0->passenger_seated = 0;
        } else {
            arg0->passenger_seated = hero_state_is_vehicle_seat(arg0->passenger);
        }
        if (flag || !arg0->passenger_seated) {
            func_L00_006EF830(arg0, arg0->passenger, 0, 1);
            arg0->moby->fA8(arg0->moby);
        } else {
            p = arg0->passenger;
            if (!p->f266D && (!(p->f2F28->f14 & 4) || !func_L00_006D2920(p))) {
                arg0->passenger->f3BA = 2;
            }
        }
    }
}
