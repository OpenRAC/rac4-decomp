#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 total;
    s32 dmg;
    s32 pct;
    s32 timer;
} Vars;

#include "pal/player_slots.h"
extern s32 current_level;
extern s32 current_mission;
extern u8 D_003BC150[];
extern void func_L00_00654088(s32, s32);
extern s32 sound_voice_is_active(s32, u8 *);
extern s16 sound_play_moby_pal(s32, s32, u8 *);
extern u8 *func_L00_005C6790(void);
extern void copy_aligned(void *, const void *, s32);
extern s32 timer_tick_pal(s32 *);

// First call: func_L00_00654088(i, -1) for each present player. Then a countdown in
// the moby's vars (+0xC, reset to (vars[0] * 5 + 2) / 6); when it runs out, every player's
// +0x2E20 value drops by vars[1], or by vars[2]% of its +0x2F24 value.
void periodic_hero_damage_update(u8 *moby) {
    Vars *vars = *(Vars **)(moby + 0xAC);
    s32 first;
    s32 i;
    s32 j;
    u8 *p;
    u8 *o;

    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        first = 1;
    } else {
        first = 0;
    }
    if (first) {
        u8 *q;

        for (i = 0, q = hero_pointers[0]; i < 10; q = hero_pointers[++i]) {
            if (q != NULL) {
                func_L00_00654088(i, -1);
            }
        }
    }
    if (sound_voice_is_active(0, moby) == 0) {
        sound_play_moby_pal(0, 4, moby);
    }
    o = func_L00_005C6790();
    if (o != NULL) {
        u8 *ov = *(u8 **)(o + 0xAC);

        if (ov != NULL) {
            ov[8] = 0x11;
        }
        copy_aligned(D_003BC150 + 0x1240, D_003BC150 + 0xED4, 0x124);
        if ((current_level == 1 || current_level == 0x15) && current_mission == 0x24) {
            D_003BC150[0x1294] = 0x80;
            D_003BC150[0x1295] = 0;
        } else {
            D_003BC150[0x1295] = 0x80;
            D_003BC150[0x1294] = 0;
        }
        D_003BC150[0x1296] = 0;
        D_003BC150[0x1297] = 0x30;
    }
    if (vars->timer == -1) {
        vars->timer = (vars->total * 5 + 2) / 6;
    } else if (timer_tick_pal(&vars->timer)) {
        vars->timer = -1;
        for (j = 0, p = hero_pointers[0]; j < 10; p = hero_pointers[++j]) {
            if (p != NULL) {
                if (vars->dmg > 0) {
                    *(f32 *)(p + 0x2E20) -= (f32)vars->dmg;
                } else if (vars->pct > 0) {
                    *(f32 *)(p + 0x2E20) -= (f32)vars->pct * 0.01f * *(f32 *)(p + 0x2F24);
                }
            }
        }
    }
}
