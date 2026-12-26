#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby4A4DF0 Moby4A4DF0;

typedef struct {
    s32 kind;
    Moby4A4DF0 *moby;
    u8 pad8[4];
    void (*fC)(Moby4A4DF0 *, Moby4A4DF0 *);
} SquadOrder;

typedef struct {
    u8 pad0[0x670];
    u8 f670;
    u8 pad671;
    u8 order_slot;
    u8 f673;
    u8 pad674[0x30];
    s16 f6A4;
    s16 f6A6;
    u8 pad6A8[0x10];
    s32 f6B8;
    SquadOrder *order;
} Vars4A4DF0;

struct Moby4A4DF0 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x46];
    u8 f67;
    u8 pad68;
    u8 f69;
    u16 f6A;
    u8 pad6C[0x40];
    Vars4A4DF0 *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x2FB8 - 0xBE];
    u8 f2FB8;
};

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x18];
} Elem20_4A4DF0;

extern Moby4A4DF0 *sphere_hit_mobys[];
extern Moby4A4DF0 *current_hero;
extern Elem20_4A4DF0 squad_command_types[];

extern SquadOrder *squad_get_member_command(u8);
extern SquadOrder *squad_command_claim(Moby4A4DF0 *, SquadOrder *);
extern void moby_set_state(Moby4A4DF0 *, s32, s32);
extern void *class_vtable_get(s16, s32, s32);
extern void squad_command_clear(Moby4A4DF0 *, SquadOrder *);
extern void squad_bot_say_order_line(Moby4A4DF0 *, s32);
extern void squad_command_release(Moby4A4DF0 *, SquadOrder *, s32);
extern s32 coll_test_sphere(Moby4A4DF0 *, s32, Moby4A4DF0 *, s32, f32);
extern void message_request(s32, s32, s32, Moby4A4DF0 *, f32, f32, f32, f32);

/* Takes up the squad order in the bot's slot: starts it, drops the one before it, picks the
   matching action and says a line about it. An order of kind 1 cancels the current one. */
void squad_bot_update_orders(Moby4A4DF0 *moby) {
    Vars4A4DF0 *vars = moby->pvars;
    SquadOrder *slot_order;

    if (vars->f670 != 0 && moby->state != 0x13) {
        return;
    }

    slot_order = squad_get_member_command(vars->order_slot);
    if (slot_order == NULL) {
        return;
    }

    if (moby->f69 == 7) {
        if (slot_order->kind == 9 && moby->f6A >= 3) {
            vars->order = squad_command_claim(moby, slot_order);
            moby_set_state(moby, 0x17, 6);
        }
        return;
    }

    if (moby->state == 0xE) {
        return;
    }

    if (slot_order->kind == 1) {
        SquadOrder *order = vars->order;
        if (order != NULL) {
            if (moby->state == 0x13) {
                if (moby->f67 < 5) {
                    moby->f67 = 2;
                }
                return;
            }
            if (moby->state == 0x12) {
                Moby4A4DF0 *m = order->moby;
                if (m != NULL && order->kind == 0xA) {
                    SquadOrder *hook = (SquadOrder *)class_vtable_get(m->class_id, 5, 0x10);
                    if (hook != NULL) {
                        hook->fC(vars->order->moby, moby);
                    }
                }
            }
            squad_command_clear(moby, vars->order);
            vars->order = NULL;
        }
        if (vars->f6A6 == 0) {
            squad_bot_say_order_line(moby, 1);
            vars->f6A6 = 0x258;
        } else {
            vars->f6A6 = 0x258;
        }
        return;
    }

    if (moby->f69 == 6 || moby->f69 == 3) {
        return;
    }

    if (vars->order != NULL) {
        squad_command_release(moby, vars->order, 0);
        vars->order = NULL;
    }

    vars->order = squad_command_claim(moby, slot_order);
    if (vars->order == NULL) {
        return;
    }

    if (vars->order->kind == 0xA) {
        s32 count = coll_test_sphere((Moby4A4DF0 *)((u8 *)vars->order->moby + 0x10), 1, moby, 0, 2.0f);
        s32 i;
        for (i = 0; i < count; i++) {
            s16 class_id = sphere_hit_mobys[i]->class_id;
            if (class_id == 0x2722 || class_id == 0x2054 || class_id == 0x2064 || class_id == 0x205E) {
                message_request(0x354B, -1, 3, moby, 0.0f, 1.0f, 0.0f, 64.0f);
                squad_command_clear(moby, vars->order);
                vars->order = NULL;
                return;
            }
        }
    }

    if (vars->order->kind == 0xC && current_hero->f2FB8 == 0) {
        squad_command_clear(moby, vars->order);
        vars->order = NULL;
        return;
    }

    squad_bot_say_order_line(moby, vars->order->kind);
    switch (vars->order->kind) {
    case 7:
        moby_set_state(moby, 8, 6);
        break;
    case 2:
        moby_set_state(moby, 0xD, 6);
        break;
    case 3:
        moby_set_state(moby, 0xF, 6);
        break;
    case 4:
        moby_set_state(moby, 0xC, 6);
        break;
    case 5:
        moby_set_state(moby, 0x10, 6);
        break;
    case 6:
        moby_set_state(moby, 0x13, 6);
        break;
    case 8:
        moby_set_state(moby, 0x11, 6);
        break;
    case 10:
        moby_set_state(moby, 0x12, 6);
        break;
    case 11:
        moby_set_state(moby, 0x14, 6);
        break;
    case 12:
        moby_set_state(moby, 0x15, 6);
        break;
    default:
        squad_command_clear(moby, vars->order);
        vars->order = NULL;
        break;
    }

    if (vars->order != NULL) {
        vars->f6B8 = squad_command_types[vars->order->kind].f4;
        vars->f673 = (u8)vars->order->kind;
        vars->f6A4 = 0;
    }
}
