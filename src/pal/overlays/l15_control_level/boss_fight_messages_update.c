#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct E_001F1480 {
    u16 count;
    u16 pad2;
    u32 unk4;
    u32 unk8;
} E_001F1480;

typedef struct {
    u8 pad0[0x50];
    f32 x50;
    s32 x54;
} Sub;

typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0x69 - 0x21];
    u8 x69;
    u8 pad6A[0xAC - 0x6A];
    Sub *xAC;
} Obj;

typedef struct {
    Obj *x0;
    s32 x4[10];
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *pvars;
} Moby;

extern E_001F1480 message_records[];
extern u32 play_time_frames;
extern s32 game_frame_count;
extern u8 *hero_list[];

extern Obj *func_L00_005DE130(void);
extern void func_00474368(void *, s32, s32);
extern void help_message_show_with_cooldown(s32, s32, s32, s32);
extern s32 message_request_once_pal(s32, s32, s32);

void boss_fight_messages_update(Moby *moby)
{
    Vars *vars = moby->pvars;
    Sub *sub;
    u8 *p;
    s32 i;

    if (vars->x0 == 0) {
        vars->x0 = func_L00_005DE130();
        return;
    }
    if (moby->state == 0) {
        message_records[0x264].count = 0;
        message_records[0x265].count = 0;
        message_records[0x266].count = 0;
        message_records[0x25E].count = 0;
        message_records[0x25A].count = 0;
        message_records[0x25B].count = 0;
        message_records[0x261].count = 0;
        message_records[0x262].count = 0;
        message_records[0x263].count = 0;
        message_records[0x25C].count = 0;
        message_records[0x25D].count = 0;
        message_records[0x260].count = 0;
        func_00474368(moby, 1, -1);
    }
    sub = vars->x0->xAC;
    if (vars->x0->x69 == 2) {
        help_message_show_with_cooldown(0x28E9, 0x261, 0x7530, 2);
        help_message_show_with_cooldown(0x28EA, 0x262, 0x7724, 2);
        help_message_show_with_cooldown(0x28EB, 0x263, 0x7918, 2);
    }
    switch (vars->x0->x20) {
    case 2:
        if (message_request_once_pal(0x28EC, 0x264, 2) != 0) {
            message_request_once_pal(0x28ED, 0x265, 2);
            message_request_once_pal(0x28EE, 0x266, 2);
        } else if (play_time_frames - message_records[0x28EC].unk4 > 5000) {
            help_message_show_with_cooldown(0x28E6, 0x25E, 0x7530, 2);
        }
        break;
    case 8:
    case 9:
    case 10:
        message_request_once_pal(0x28E2, 0x25A, 2);
        message_request_once_pal(0x28E3, 0x25B, 2);
        break;
    case 5:
        help_message_show_with_cooldown(0x28E9, 0x261, 0x7530, 2);
        help_message_show_with_cooldown(0x28EA, 0x262, 0x7724, 2);
        help_message_show_with_cooldown(0x28EB, 0x263, 0x7918, 2);
        break;
    }
    if (sub->x50 / (f32)sub->x54 < 0.25f) {
        help_message_show_with_cooldown(0x28E4, 0x25C, 0x15F90, 2);
        help_message_show_with_cooldown(0x28E5, 0x25D, 0x16184, 2);
    }
    for (i = 0, p = hero_list[0]; i < 10; p = hero_list[++i]) {
        if (p != 0) {
            f32 hi = *(f32 *)(p + 0x2F24);
            if (hi / 5.0f < (f32)vars->x4[i] - *(f32 *)(p + 0x2E20) && *(f32 *)(p + 0x2E20) < hi * 0.5f) {
                help_message_show_with_cooldown(0x28E8, 0x260, 0x7530, 2);
            }
            if (game_frame_count % 300 != 0) {
                vars->x4[i] = *(f32 *)(p + 0x2E20);
            }
        }
    }
}
