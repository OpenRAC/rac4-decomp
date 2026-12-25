#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct VehicleVars {
    char _p0[0x2B0];
    s32 f2B0;
} VehicleVars;

typedef struct Vehicle {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    VehicleVars *fAC;
} Vehicle;

typedef struct Type5 {
    char _p0[0x27B];
    u8 f27B;
} Type5;

typedef struct Type6 {
    char _p0[0x3C];
    u8 f3C;
} Type6;

struct Hero;

typedef struct HeroMethods {
    char _p0[0x38];
    void (*f38)(struct Hero *);
    s32 (*f3C)(struct Hero *, s32, s32, s32, s32);
    char _p40[0x4C - 0x40];
    s32 (*f4C)(struct Hero *);
} HeroMethods;

typedef struct Hero {
    char _p0[0x14];
    HeroMethods *f14;
    char _p18[0xA0 - 0x18];
    u128 fA0;
    s32 fB0;
    s32 fB4;
    char _pB8[0x1784 - 0xB8];
    s32 f1784;
    char _p1788[0x25D4 - 0x1788];
    s32 f25D4;
    char _p25D8[0x2659 - 0x25D8];
    u8 f2659;
    char _p265A[0x2662 - 0x265A];
    u8 f2662;
    char _p2663[0x266D - 0x2663];
    u8 f266D;
    char _p266E[0x2DDC - 0x266E];
    s32 f2DDC;
    char _p2DE0[0x2DF0 - 0x2DE0];
    Vehicle *f2DF0;
    char _p2DF4[0x2E20 - 0x2DF4];
    f32 f2E20;
    char _p2E24[0x2EF0 - 0x2E24];
    s32 f2EF0;
    char _p2EF4[0x2EFC - 0x2EF4];
    Type5 *f2EFC;
    char _p2F00[0x2F10 - 0x2F00];
    s32 f2F10;
} Hero;

extern s32 is_online_game;

extern Vehicle *func_0042E7E0(s32 a, s32 b, s32 c);
extern void func_0042F150(Vehicle *a, s32 b);
extern void camera_reset(s32 a, s32 b);
extern s32 message_request_every_nth(s16 a, s16 b, s32 c, s32 d);
extern Type6 *func_00476F70(s32 a);
extern void hero_reset_inventory(Hero *a);
extern void func_0051B9A0(Hero *a);
extern void func_005253B8(Hero *a, u128 *b, u128 *c, f32 d);
extern void func_0053DED0(s32 *a, u8 *b, s32 n);

static __inline__ void get_u8(s32 *msg, u8 *out) {
    func_0053DED0(msg, out, 1);
}

/* Makes the held object of a kind and starts it. */
static __inline__ void hold(Hero *hero, s32 ticks, s32 kind) {
    Vehicle *made = func_0042E7E0(hero->f2EF0, ticks, kind);

    hero->f2DF0 = made;
    func_0042F150(made, hero->f2F10);
    hero->f2E20 = 1.0f;
}

/* Handles a vehicle message for the hero. Kinds 5 and 7 to 9 put the hero in a new vehicle for a
   number of seconds; kind 6 lets it go and records how it ended. */
void func_00527288(Hero *hero, s32 *message)
{
    u8 bytes[4];
    s32 ticks;
    u128 saved;
    u32 kind;
    Vehicle *vehicle;
    VehicleVars *vehicle_vars;
    Type6 *obj;

    kind = *message & 0xF;
    switch (kind) {
    case 5:
    case 7:
    case 8:
    case 9:
        if (hero->f25D4 == 0x14) {
            return;
        }
        if (hero->f2DF0 != NULL) {
            return;
        }
        get_u8(message, &bytes[0]);
        get_u8(message, &bytes[1]);
        func_00476F70(hero->f2EF0)->f3C = 3;
        if (hero->f266D != 0) {
            saved = hero->fA0;
            func_005253B8(hero, &hero->fA0, &hero->fA0, -0.7f);
            func_0051B9A0(hero);
            hero->fA0 = saved;
        }
        hero_reset_inventory(hero);
        hero->f14->f3C(hero, 0x31, 1, 1, 1);
        hero->f2EFC->f27B = 1;
        hero->f2659 = 0;
        hero->f2DDC = 0;
        if (hero->f266D != 0) {
            camera_reset(hero->f14->f4C(hero), 1);
        }
        hero->f2662 = 1;
        hero->fB0 = 0;
        hero->fB4 = 0;
        hero->f1784 = 0;
        ticks = bytes[1] * 50;
        hero->f14->f38(hero);
        kind = *message & 0xF;
        if (kind == 5) {
            if (is_online_game == 1 && hero->f266D != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 1);
        } else if (kind == 8) {
            if (is_online_game == 1 && hero->f266D != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 0);
        } else if (kind == 9) {
            if (is_online_game == 1 && hero->f266D != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 3);
        } else {
            if (is_online_game == 1 && hero->f266D != 0) {
                message_request_every_nth(0x2992, 0x309, 3, 2);
            }
            hold(hero, ticks, 2);
        }
        obj = func_00476F70(hero->f2EF0);
        if (obj != NULL) {
            obj->f3C = 3;
        }
        break;
    case 6:
        get_u8(message, &bytes[2]);
        get_u8(message, &bytes[3]);
        obj = func_00476F70(hero->f2EF0);
        if (obj != NULL) {
            obj->f3C = 1;
        }
        vehicle = hero->f2DF0;
        if (vehicle != NULL && vehicle->f20 != 0xFE) {
            if (vehicle->f20 == 0xFD) {
                hero->f2DF0 = NULL;
                return;
            }
            vehicle_vars = vehicle->fAC;
            if (vehicle_vars != NULL) {
                if (bytes[2] != 0) {
                    vehicle_vars->f2B0 = 2;
                } else if (bytes[3] != 0) {
                    vehicle_vars->f2B0 = 3;
                } else {
                    vehicle_vars->f2B0 = 1;
                }
            }
        }
        hero->f2DF0 = NULL;
        break;
    }
}
