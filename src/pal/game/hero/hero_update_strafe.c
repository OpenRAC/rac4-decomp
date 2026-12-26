#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u16 count;
    u16 f2;
    u32 best;
    u32 flags;
} StatRecord;

extern s32 timer_tick_short(s16 *arg0);
extern void hero_turn_to_camera(u8 *arg0);
extern s32 func_00526388(u8 *arg0);
extern s32 current_level;
extern StatRecord player_action_records[];
extern u32 play_time_frames;

/* Saves the wanted heading and direction, zeroes the speed briefly when the strafe direction
   switches between 0 and 1, updates progress entry 3 when func_00526388 reports true, then turns
   to the camera. */
void hero_update_strafe(u8 *hero) {
    f32 speed_scale;
    s32 direction;
    s16 v;
    StatRecord *p;
    StatRecord *base;

    *(f32 *)(hero + 0x5F8) = *(f32 *)(hero + 0x17A0);
    *(u128 *)(hero + 0x5E0) = *(u128 *)(hero + 0x1790);
    timer_tick_short((s16 *)(hero + 0x608));
    timer_tick_short((s16 *)(hero + 0x60A));
    direction = *(u8 *)(hero + 0x5F7);
    speed_scale = 1.0f;
    if (direction == 0) {
        *(s16 *)(hero + 0x60A) = 3;
        if (*(s16 *)(hero + 0x608) != 0) {
            speed_scale = direction / 3;
        }
    } else if (direction == 1) {
        v = *(s16 *)(hero + 0x60A);
        *(s16 *)(hero + 0x608) = 3;
        if (v != 0) {
            speed_scale = (3 - v) / 3;
        }
    }
    *(f32 *)(hero + 0x1784) = *(f32 *)(hero + 0x1784) * speed_scale;
    if (func_00526388(hero) != 0) {
        base = player_action_records;
        p = &base[3];
        if (base[3].count < 0xFFFF) {
            base[3].count++;
        }
        if (play_time_frames > p->best) {
            p->best = play_time_frames;
        }
        p->flags = p->flags | (1 << ((current_level - 1) % 20)) | 0x80000000;
    }
    hero_turn_to_camera(hero);
    *(s32 *)(hero + 0x17A8) = 0;
    *(s32 *)(hero + 0x17A4) = 0;
}
