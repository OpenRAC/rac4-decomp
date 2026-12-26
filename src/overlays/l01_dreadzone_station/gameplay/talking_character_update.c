#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 func_L00_005BC980(void *);
extern f32 func_L00_005BCEC8(f32, f32);
extern s32 func_L00_005E6058(void *, s32, s32);
extern s32 func_L00_005E60D0(s32, s32);
extern void func_L00_005E75B0(void *, s32, s32, f32);
extern void func_L00_005EA368(void *, f32, void *, f32, f32, f32, s32);
extern int talking_character_init(void *);
extern s32 talking_character_play_line(u8 *);
extern s32 talking_character_line_is_pending(u8 *);
extern void talking_character_pick_look_point(u8 *);
extern s32 area_contains_any_player(s32);
extern void moby_set_state_level(u8 *, s32, s32);
extern s32 multiplayer_match_mode, coop_campaign_active, D_171C14[];
s32 game_state = 0;
extern u8 *moby_array_short, *hero_pointers_short[];
typedef struct { s32 f0, f4, linked_moby_index, fC, anim_timer, line_timer, look_timer; f32 turn_speed; u8 pad[16]; vu0_q hero_position; } TalkingCharacterVars;

static __inline__ f32 func_004BC1B8_angle(TalkingCharacterVars *p, u8 *a0) {
    vu0_q v = p->hero_position;
    vu0_q w = *(vu0_q *)(a0 + 0x10);
    return func_L00_005BCEC8(vec_x(v) - vec_x(w), vec_y(v) - vec_y(w));
}

static __inline__ int claim(u8 *p, int m) {
    if (!(*p & m)) { *p |= m; return 1; }
    return 0;
}

static __inline__ int claim1(u8 *p) {
    if ((*p ^ 1) & 1) { *p |= 1; return 1; }
    return 0;
}

/* Update visibility, timers, targeting and the corresponding object entry. */
void talking_character_update(u8 *moby) {
    TalkingCharacterVars *vars = *(TalkingCharacterVars **)(moby + 0xAC);
    u8 *hero;
    s32 state, i;
    if (talking_character_init(moby)) return;
    if (multiplayer_match_mode == 0 && coop_campaign_active == 0 && !(D_171C14[0] & 0x10000000)) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        return;
    }
    if (game_state == 2) {
        moby[0x31] = 0;
        *(u16 *)(moby + 0x34) |= 1;
        *(u16 *)(moby_array_short + vars->linked_moby_index * 256 + 0x34) |= 1;
        moby_array_short[vars->linked_moby_index * 256 + 0x31] = 0;
    } else {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
        *(u16 *)(moby_array_short + vars->linked_moby_index * 256 + 0x34) &= ~1;
        moby_array_short[vars->linked_moby_index * 256 + 0x31] = 1;
    }
    switch (moby[0x69]) {
    case 0:
        if (claim(moby + 0xBE, 2)) {
            vars->look_timer = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            talking_character_pick_look_point(moby);
        }
        if (func_L00_005BC980(&vars->look_timer)) {
            vars->look_timer = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            talking_character_pick_look_point(moby);
        }
        if (area_contains_any_player(vars->f0))
            moby_set_state_level(moby, 1, 1);
        break;
    case 1:
        if (claim(moby + 0xBE, 2)) {
            vars->look_timer = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
            talking_character_pick_look_point(moby);
            vars->line_timer = (s32)(60.0f * (f32)func_L00_005E60D0(20, 40));
        }
        state = moby[0x20];
        if (state == 1) {
            if (func_L00_005BC980(&vars->look_timer)) {
                vars->look_timer = (s32)(60.0f * (f32)func_L00_005E60D0(7, 9));
                talking_character_pick_look_point(moby);
            }
            if (moby[0x20] == state && func_L00_005BC980(&vars->line_timer) && func_004BC1B8_angle(vars, moby) < 3.0f) {
                vars->line_timer = (s32)(60.0f * (f32)func_L00_005E60D0(20, 40));
                if (talking_character_play_line(moby)) moby_set_state_level(moby, 2, -1);
            }
        }
        if (!area_contains_any_player(vars->f4)) moby_set_state_level(moby, 1, 0);
        break;
    }
    switch (moby[0x20]) {
    case 1:
        if (claim1(moby + 0xBE)) {
            vars->anim_timer = (s32)(60.0f * (f32)func_L00_005E60D0(3, 6));
            func_L00_005E75B0(moby, 0, 10, 0.0f);
        }
        if (func_L00_005BC980(&vars->anim_timer)) {
            vars->anim_timer = (s32)(60.0f * (f32)func_L00_005E60D0(3, 6));
            func_L00_005E75B0(moby, func_L00_005E60D0(0, 2), 10, 0.0f);
        }
        break;
    case 2:
        if (claim1(moby + 0xBE)) {
            func_L00_005E75B0(moby, 3, 10, 0.0f);
        }
        for (i = 0, hero = hero_pointers_short[0]; i < 10; hero = hero_pointers_short[++i]) {
            if (hero && func_L00_005E6058(hero + 0xA0, vars->f4, 0)) {
                vars->hero_position = *(vu0_q *)(hero + 0xA0);
                break;
            }
        }
        if (!talking_character_line_is_pending(moby)) moby_set_state_level(moby, 1, 1);
        break;
    }
    func_L00_005EA368(moby + 0xF8, func_004BC1B8_angle(vars, moby), &vars->turn_speed, 0.0034906587f, 0.0034906587f, 0.15707964f, 0);
    *(vu0_q *)(moby_array_short + vars->linked_moby_index * 256 + 0xF0) = *(vu0_q *)(moby + 0xF0);
}
