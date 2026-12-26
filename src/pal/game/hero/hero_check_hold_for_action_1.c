#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { u8 pad[0xA8]; u8 flags[0x100]; } Tab_00535E60;
extern Tab_00535E60 game_settings;
s32 is_online_game = 0;

typedef struct Self Self;
typedef struct VT {
    u8 pad0[0x3C];
    void (*act)(Self *, s32, s32, s32, s32);
    u8 pad40[0x10];
    s32 (*busy)(Self *);
} VT;

typedef struct Ctl {
    u8 pad0[0x1A0];
    s32 mask;
} Ctl;

struct Self {
    u8 pad0[0x14];
    VT *vt;
    u8 pad18[0x358];
    s32 x370;
    u8 pad374[0x46];
    s16 x3BA;
    u8 pad3BC[0x1F5C];
    s32 x2318;
    u8 pad231C[0x2B8];
    s32 x25D4;
    u8 pad25D8[0x928];
    Ctl *ctl;
    u8 pad2F04[0xC];
    s32 x2F10;
    u8 pad2F14[0x88];
    s32 timer;
};

extern s32 pad_button_remap_for_player(s32, s32);
extern s32 timer_tick_pal(s32 *);

void hero_check_hold_for_action_1(Self *p) {
    if (p->x3BA == 0 && (p->ctl->mask & pad_button_remap_for_player(4, p->x2F10)) && timer_tick_pal(&p->timer) != 0
        && p->x370 > 0 && (game_settings.flags[p->x2F10] != 2 || p->x2318 == 5) && p->x25D4 != 20
        && p->vt->busy(p) == 0) {
        p->vt->act(p, 1, 1, 0, 1);
        return;
    }
    if (!(p->ctl->mask & pad_button_remap_for_player(4, p->x2F10)) && game_settings.flags[p->x2F10] != 0) {
        if (is_online_game == 1) {
            p->timer = 4;
        } else {
            p->timer = 8;
        }
    }
}
