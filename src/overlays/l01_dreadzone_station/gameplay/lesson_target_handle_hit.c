#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x3C];
    u8 *moby;
} Target;

extern Target hit_records[];

extern void recent_weapons_try_add_level(u8 *, s32, s32);
extern s32 moby_get_action(u8 *);
extern s32 color_pulse_step(f32 *, s32, s32, f32);
extern s32 rand_int(s32, s32);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 moby_start_action(void *, s32, s32 (*)(void *, s32), s32, s32, s32, f32);
extern s32 lesson_target_hit_action_event(void *, s32);

/* Updates the object timer, handles a pending hit and clears the target index. */
s32 lesson_target_handle_hit(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *hit;
    u8 c;
    s32 n;

    recent_weapons_try_add_level(moby, 5, -1);
    if (moby_get_action(moby) != 1 && moby[0x20] != 4) {
        if (moby[0x23] < 0x78) {
            moby[0x23] = moby[0x23] + 5.0f;
        } else {
            n = color_pulse_step((f32 *)(vars + 0x2A0), 0x78, 0xAA, 0.10471976548433304f) + rand_int(-9, 9);
            moby[0x23] = n;
            c = moby[0x23] > 0xAA ? 0xAA : moby[0x23];
            moby[0x23] = c < 0x78 ? 0x78 : c;
        }
    } else if (moby[0x23] >= 7) {
        moby[0x23] = moby[0x23] - 5.0f;
    } else {
        moby[0x23] = 0;
    }
    if (moby[0x2C] == 0xFF || (&hit_records[0] + moby[0x2C])->moby != moby) {
        hit = NULL;
    } else {
        hit = moby_damage_get(moby, 0x800, 0);
    }
    if (hit != NULL && *(s32 *)(vars + 0x29C) != 0 && moby_get_action(moby) == 0 && moby[0x20] != 4 &&
        (*(u16 *)(moby + 0x34) & 0x4000)) {
        moby_start_action(moby, 1, lesson_target_hit_action_event, 1, 0, 0, 0.0f);
    }
    moby[0x2C] = 0xFF;
    return 1;
}
