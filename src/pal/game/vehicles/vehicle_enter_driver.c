/* cflags: -mno-split-addresses */
#include "common.h"

#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Moby {
    char pad0[0x34];
    u16 mode_bits;
    char pad36[0x98 - 0x36];
    s32 f98;
} Moby;

typedef struct Type3 {
    char pad0[0xB8];
    Moby *parent;
    s16 class_id;
    u8 fBE;
} Type3;

struct Hero;

typedef struct HeroMethods {
    char pad0[0x3C];
    s32 (*set_state)(struct Hero *, s32, s32, s32, s32);
    char pad40[0x4C - 0x40];
    s32 (*get_screen_index)(struct Hero *);
} HeroMethods;

typedef struct Hero {
    char pad0[0x14];
    HeroMethods *methods;
    char pad18[0xA0 - 0x18];
    vu0_q position;
    char padB0[0x2662 - 0xB0];
    u8 f2662;
    char pad2663[0x266D - 0x2663];
    u8 is_local;
    char pad266E[0x2EF0 - 0x266E];
    Moby *moby;
    void *vehicle;
    s32 f2EF8;
    char pad2EFC[0x2F00 - 0x2EFC];
    void *f2F00;
    char pad2F04[0x2F14 - 0x2F04];
    s32 team;
    s32 f2F18;
} Hero;

typedef struct Vehicle {
    char pad0[0x2B0];
    Type3 *moby;
    char pad2B4[0x2B8 - 0x2B4];
    Hero *driver;
    char pad2BC[0x2D8 - 0x2BC];
    s32 flags;
    char pad2DC[0x2FC - 0x2DC];
    u8 f2FC;
    char pad2FD[0x328 - 0x2FD];
    Hero *f328;
} Vehicle;

extern s32 is_online_game;
extern s32 D_0021EE58;
extern u8 D_221280[];

void rumble_stop_hero(s32 arg0, const u8 *arg1);
s32 func_0044E708(s32 unused, Hero *owner, vu0_q arg, s32 pass);
s32 message_request_once(s16 arg0, s16 arg1, s32 arg2);
void ui_overlays_request_forward(s32 index, u32 mask, s32 enable);

/* Link the active object and update the action flags and handlers. */
void vehicle_enter_driver(Vehicle *arg0, Hero *arg1)
{
    s32 flags;

    if (arg0->f328 != arg1) {
        if (is_online_game == 1 || arg0->moby->class_id != 0x2054) {
            func_0044E708((s32)D_221280, arg1, arg1->position, 0);
        }
        if (is_online_game == 1 && arg0->moby->class_id == 0x2054) {
            func_0044E708((s32)D_221280, arg1, arg1->position, 1);
        }
    }
    if (arg1->is_local != 0) {
        rumble_stop_hero(0, arg1->f2F00);
        ui_overlays_request_forward(arg1->methods->get_screen_index(arg1), 1, 0);
        if (is_online_game == 0 && D_0021EE58 == 1) {
            ui_overlays_request_forward(arg1->methods->get_screen_index(arg1), 8, 0);
        }
    }
    arg0->driver = arg1;
    arg0->f328 = 0;
    arg0->flags &= 0xFFFFFBD1;
    arg0->moby->parent = arg1->moby;
    arg1->f2F18 = 5;
    arg1->vehicle = arg0;
    arg1->f2EF8 = 0;
    arg1->methods->set_state(arg1, 0x31, 1, 0, 1);
    arg0->f2FC = 1;
    if (arg0->flags & 0x04800000) {
        arg1->moby->mode_bits |= 0x800;
    }
    arg1->moby->f98 = 0;
    if (!(arg0->flags & 0x800000) && (arg1->is_local != 0 || !(arg0->flags & 0x04000000))) {
        arg1->f2662 = 1;
    }
    if (arg1->team == 0) {
        arg0->moby->fBE |= 0x10;
        arg0->moby->fBE &= ~8;
    } else if (arg1->team == 1) {
        arg0->moby->fBE |= 8;
        arg0->moby->fBE &= ~0x10;
    }
    if (is_online_game == 1 && arg1->is_local != 0) {
        message_request_once(0x2993, 0x30A, 2);
    }
    flags = arg1->is_local;
    if (flags == 0) {
        flags = arg0->flags | 0x20;
    } else {
        flags = arg0->flags | 4;
    }
    arg0->flags = flags;
}
