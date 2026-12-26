/* cflags: @divpad */
#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *hero_pointers[10];
extern s32 multiplayer_match_mode;
extern s32 coop_campaign_active;
extern s32 station_boss_hero_defeat_count;

extern s32 station_boss_is_dead(u8 *);
extern s32 func_L01_00509D48(u8 *);
extern void moby_set_far_drawing(void *, f32, f32, f32);
extern void moby_motion_update(u8 *);
extern void station_boss_enter_state(u8 *, s32, s32, s32);

/* Second per-frame update of the station boss: counts frames, updates motion, knocks out its
   turrets after more than 150 health is lost, and counts once when the heroes are down while its
   health is under 95 percent. */
void station_boss_post_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *turret;
    s32 state;
    s32 i;
    f32 health;
    f32 max_health;
    f32 health_ratio;

    if (station_boss_is_dead(moby) != 0) {
        return;
    }
    if (*(u16 *)(moby + 0x6A) < 0xFFFF) {
        *(u16 *)(moby + 0x6A) += 1;
    }
    state = moby[0x20];
    if (state != 0x14 && state != 0x16 && state != 0x15) {
        moby_set_far_drawing(moby, 40.0f, -1.0f, 0.0f);
        moby_motion_update(moby);
    } else {
        moby_set_far_drawing(moby, 0.0f, -1.0f, 0.0f);
    }
    if (*(f32 *)(vars + 0x6CC) - *(f32 *)(vars + 0x280) > 150.0f && func_L01_00509D48(moby) != 0) {
        for (i = 0; i < 6; i++) {
            turret = ((u8 **)(vars + 0x6B0))[i];
            if (turret != 0 && *(s16 *)(turret + 0xBC) == 0x2689 && turret[0x20] != 0xFE) {
                if (turret[0x20] != 0xFD) {
                    station_boss_enter_state(moby, 0x13, -1, 0);
                    *(s32 *)(vars + 0x6A8) = 1;
                }
            }
        }
    }
    if (*(s32 *)(vars + 0x614) != 0 || moby[0x20] == 0x12 || moby[0x20] == 0x13 || moby[0x20] == 0x14 ||
        moby[0x20] == 0x16 || moby[0x20] == 0x15) {
        *(s16 *)(vars + 0x2AA) = 5;
    }
    if (*(s32 *)(vars + 0x834) != 0) {
        return;
    }
    if (*(f32 *)(hero_pointers[0] + 0x2E20) <= 0.0f) {
        health = *(f32 *)(vars + 0x280);
        max_health = (f32)*(s32 *)(vars + 0x284);
        health_ratio = health / max_health;
        if (multiplayer_match_mode == 0 && coop_campaign_active == 1 && *(f32 *)(hero_pointers[1] + 0x2E20) <= 0.0f) {
            if (health_ratio < 0.95f) {
                station_boss_hero_defeat_count++;
                *(s32 *)(vars + 0x834) = 1;
            }
        } else if (multiplayer_match_mode != 0 || coop_campaign_active != 1) {
            if (health_ratio < 0.95f) {
                station_boss_hero_defeat_count++;
                *(s32 *)(vars + 0x834) = 1;
            }
        }
    }
}
