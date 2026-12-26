#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x8C];
    u8 *data;
} Moby;

typedef struct {
    u8 pad0[0x6C];
    s32 area;
    u8 pad70[4];
    s32 capture_seconds;
    u8 pad78[4];
    s32 time_left;
    s32 capture_frames_left;
} Data;

extern s32 timer_tick_pal(s32 *);
extern s32 moby_get_target_flags(void *);
extern u8 *moby_pvar_header_word0c(void *);
extern s32 area_contains_point(u128, s32);
extern void sound_play_moby_pal(s32, s32, void *);
extern s32 text_get(s32);
extern void hud_counter_show_default(s32, s32, s32, s32);
extern void hud_popup_show_time_default(s32, s32, s32);
extern void *D_0028CB20[];
extern s32 D_0021E8A4;
extern s32 coop_campaign_active;

/* Per-frame update of a capture objective: tags the linked objects, checks whether one of
 * them is in range, advances the timer and shows the percentage to one or both players. */
void capture_objective_update(Moby *moby) {
    Data *vars = (Data *)moby->data;
    Moby *other;
    s32 occupied = 0;
    s32 i = 0;
    s32 old;
    s32 now;

    timer_tick_pal((s32 *)((u8 *)vars + 0x7C));
    other = D_0028CB20[0];
    for (i = 0; other != 0; other = D_0028CB20[++i]) {
        if (moby_get_target_flags(other) == 0x10) {
            u8 *p = moby_pvar_header_word0c(other);
            if (p != 0) {
                *(s32 *)(p + 0x30) = vars->area;
            }
        }
        if (moby_get_target_flags(other) == 8 || moby_get_target_flags(other) == 0x10) {
            if (area_contains_point(other->pos, vars->area) != 0) {
                occupied = 1;
                break;
            }
        }
    }
    old = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 50.0f) * 100.0f);
    if (occupied) {
        timer_tick_pal((s32 *)((u8 *)vars + 0x80));
    }
    now = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 50.0f) * 100.0f);
    if (old != now) {
        sound_play_moby_pal(0, 0x110, moby);
    }
    hud_counter_show_default(0, text_get(0x363C), now, 100);
    hud_popup_show_time_default(0, text_get(0x255D), vars->time_left);
    if (D_0021E8A4 == 0 && coop_campaign_active == 1) {
        hud_counter_show_default(1, text_get(0x363C), now, 100);
        hud_popup_show_time_default(1, text_get(0x255D), vars->time_left);
    }
}
