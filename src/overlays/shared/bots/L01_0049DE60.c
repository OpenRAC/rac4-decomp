/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x1C];
    s32 f1C;
    u8 pad20[0x1C0];
    u32 flags[8];
} Squad;

typedef struct {
    u8 pad00[0x10];
    s32 f10;
} Contact;

typedef struct {
    u8 pad000[0x310];
    vu0_q target_position;
    void *f320;
    u8 pad324[0xA];
    s16 f32E;
    u8 pad330[0x340];
    u8 override_state;
    u8 f671;
    u8 bot_index;
    u8 f673;
    u8 f674;
    u8 f675;
    u8 f676;
    u8 f677;
    u8 pad678[0xF];
    u8 f687;
    u8 pad688[0x1A];
    s16 f6A2;
    s16 f6A4;
    s16 f6A6;
    u8 pad6A8[0x14];
    s32 f6BC;
    u8 pad6C0[0x50];
    vu0_q home_position;
    u8 pad720[0x4E];
    s16 f76E;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x48];
    u8 order;
    u8 pad6A[0x42];
    Vars *vars;
    u8 padB0[0xE];
    u8 fBE;
} Moby;

extern s32 game_frame_count;
extern Squad *func_0047D4E8(void);
extern u8 func_L01_005B4F70(Moby *, s32);
extern s32 func_L01_005A2F40(Moby *, vu0_q *);
extern void moby_set_state(Moby *, s32, s32);
extern Contact *func_0047BBD8(void *);
extern void func_0047BC80(Moby *);
extern void func_L01_004A7570(Moby *, s32);
extern void func_L01_004A8140(Moby *);
extern s32 moby_get_action(Moby *);
extern s32 func_L01_004A4C48(Moby *);
extern void func_L01_004A89F8(s32, s32);
extern s32 moby_start_action(Moby *, s32, void (*)(s32, s32), s32, s32, s32, f32);

/* Whether the substate is new: only the first call after a change says so. */
static __inline__ s32 entered_substate(Moby *moby) {
    if (!(moby->fBE & 2)) {
        moby->fBE |= 2;
        return 1;
    }
    return 0;
}

/* Returns the distance between two points in the ground plane. */
static __inline__ f32 flat_distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q v = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Runs a squad member's current order (f69): on the first call of an order it sets the stance and the squad flag, then checks the target and says when to shoot. */
void func_L01_0049DE60(Moby *moby) {
    Vars *vars = moby->vars;
    Squad *squad = func_0047D4E8();
    Contact *motion;

    if (vars->override_state != 0) {
        return;
    }
    switch (moby->order) {
    case 0:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 0);
            squad->flags[vars->bot_index] &= 0xFFFFFFFE;
        }
        if (vars->f320 != NULL || func_L01_005A2F40(moby, &vars->target_position) != 0) {
            if (vars->f6A6 == 0 && vars->override_state == 0) {
                moby_set_state(moby, 2, 1);
            }
        }
        break;
    case 1:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 1);
            squad->flags[vars->bot_index] &= 0xFFFFFFFE;
        }
        if (func_L01_005A2F40(moby, &vars->target_position) != 0 && vars->override_state == 0) {
            if (flat_distance(moby->position, vars->target_position) > 20.0f) {
                motion = func_0047BBD8(vars->f320);
                if (motion == NULL || motion->f10 == 0) {
                    if (vars->f32E <= 0) {
                        func_0047BC80(moby);
                    }
                    break;
                }
            }
            moby_set_state(moby, 5, 2);
        }
        break;
    case 2:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 2);
            squad->flags[vars->bot_index] &= 0xFFFFFFFE;
            vars->f687 = 0;
            vars->f76E = 0;
        }
        if (func_L01_005A2F40(moby, &vars->target_position) == 0 && !entered_substate(moby) && vars->override_state == 0) {
            if (vars->f76E > 300) {
                func_L01_004A7570(moby, vars->f76E < 600);
            }
            moby_set_state(moby, 2, 1);
        }
        if (vars->f76E < 30000) {
            vars->f76E++;
        }
        if ((game_frame_count & 0x1F) == (((s32)moby >> 8) & 0x1F) && squad->f1C >= 4) {
            func_L01_004A8140(moby);
        }
        if (vars->f674 != 1 && vars->f674 < 8 && moby_get_action(moby) == 0 && vars->f677 != 0 && vars->f6A2 == 0 &&
            moby->state != 6 && moby->state != 5) {
            if (func_L01_004A4C48(moby) != 0 && vars->f676 == 0) {
                moby_start_action(moby, 4, func_L01_004A89F8, 0, 0, 0, 0.0f);
            } else {
                vars->f6A2 = 10;
            }
        }
        break;
    case 3:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 2);
            squad->flags[vars->bot_index] &= 0xFFFFFFFE;
        }
        break;
    case 4:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 0);
            squad->flags[vars->bot_index] |= 1;
        }
        break;
    case 5:
        squad->flags[vars->bot_index] |= 1;
        moby->state = 1;
        moby->order = 5;
        vars->home_position = moby->position;
        break;
    case 6:
        if (entered_substate(moby)) {
            func_L01_005B4F70(moby, 1);
            squad->flags[vars->bot_index] &= 0xFFFFFFFE;
        }
        if (vars->f6BC != 0 && vars->f674 == 2 && moby_get_action(moby) == 0 && vars->f677 != 0 && vars->f6A2 == 0 &&
            (moby->state == 8 || moby->state == 0x11)) {
            if (func_L01_004A4C48(moby) != 0 && vars->f676 == 0) {
                moby_start_action(moby, 4, func_L01_004A89F8, 0, 0, 0, 0.0f);
            } else {
                vars->f6A2 = 10;
            }
        }
        break;
    case 7:
        if (entered_substate(moby)) {
            squad->flags[vars->bot_index] |= 1;
        }
        break;
    }
}
