#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Vars {
    s32 previous_index;
    f32 fade;
    u8 pad8[4];
    s16 time_bonus;
    u8 padE[0x1C - 0xE];
    s32 next_index;
    s32 sound;
} Vars;

typedef struct Moby {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x31 - 0x24];
    u8 x31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x70 - 0x36];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *pvars;
    u8 padB0[0xE];
    u8 xBE;
} Moby;

extern s32 game_difficulty;
extern s32 draw_callbacks;
extern u8 *moby_array;

extern void checkpoint_init(Moby *);
extern void checkpoint_bob(Moby *);
extern s32 moby_spark_nearby_hero(Moby *);
extern void *func_L00_005DE138(void);
extern void checkpoint_course_add_time(void *, s32);
extern void moby_marker_add_forward(Moby *, s32, s32);
extern void checkpoint_course_record_pass(void *, Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void callback_list_append_pal(void *, void (*)(), void *);
extern void checkpoint_draw_glow();
extern s32 checkpoint_is_passed(s32);
extern void moby_delete_pal(Moby *);
extern s32 sound_is_playing_on_moby_pal(Moby *, s16);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void sound_stop_handle(s32);

static inline s32 first(Moby *m)
{
    if ((m->xBE ^ 1) & 1) {
        m->xBE |= 1;
        return 1;
    }
    return 0;
}

/* Updates one checkpoint of a course: it waits until the previous one is passed, bobs and fades
   in, and when reached adds its time bonus to the course, arms the next one and fades away. It
   hums while it is shown. */
void checkpoint_update(Moby *moby)
{
    Vars *pvars;
    void *course;
    void *other_course;
    Moby *previous;
    Moby *next;
    Moby *follower;

    if (moby->state == 0) {
        checkpoint_init(moby);
        return;
    }
    pvars = moby->pvars;
    switch (moby->state) {
    case 2:
        if (first(moby)) {
            moby->x31 = 1;
            moby->alpha = 0x40;
            moby->flags &= 0xFFFE;
        }
        checkpoint_bob(moby);
        if (game_difficulty == 0 && moby_spark_nearby_hero(moby) != 0) {
            course = func_L00_005DE138();
            if (pvars->time_bonus != 0) {
                checkpoint_course_add_time(course, pvars->time_bonus);
            }
            moby_marker_add_forward(moby, 0x11, -1);
            checkpoint_course_record_pass(course, moby);
            moby->alpha = 0x80;
            pvars->fade = 1.0f;
            func_00474368(moby, 6, -1);
            callback_list_append_pal(&draw_callbacks, checkpoint_draw_glow, moby);
            if (pvars->previous_index == -1) {
                break;
            }
            previous = (Moby *)(moby_array + (pvars->previous_index << 8));
            if (previous == 0 || previous->state == 0xFE || previous->state == 0xFD || previous->state == 5 || previous->state == 6 ||
                previous->state == 7 || previous->state == 8) {
                break;
            }
            checkpoint_course_record_pass(course, previous);
            func_00474368(previous, 7, -1);
            break;
        }
    case 1:
        if (checkpoint_is_passed(pvars->previous_index) == 0) {
            break;
        }
        func_00474368(moby, 3, -1);
        if (pvars->next_index == -1) {
            break;
        }
        next = (Moby *)(moby_array + (pvars->next_index << 8));
        if (next == 0 || next->state == 0xFE || next->state == 0xFD) {
            break;
        }
        func_00474368(next, 2, -1);
        break;
    case 3:
        if (first(moby)) {
            moby->x31 = 1;
            moby->flags &= 0xFFFE;
        }
        checkpoint_bob(moby);
        pvars->fade += 0.060000002f;
        if (1.0f <= pvars->fade) {
            pvars->fade = 1.0f;
            func_00474368(moby, 4, -1);
        }
        moby->alpha = pvars->fade * 200.0f;
        if (moby_spark_nearby_hero(moby) != 0) {
            other_course = func_L00_005DE138();
            if (pvars->time_bonus != 0) {
                checkpoint_course_add_time(other_course, pvars->time_bonus);
            }
            checkpoint_course_record_pass(other_course, moby);
            func_00474368(moby, 5, -1);
        }
        moby_marker_add_forward(moby, 0x11, -1);
        callback_list_append_pal(&draw_callbacks, checkpoint_draw_glow, moby);
        break;
    case 4:
        checkpoint_bob(moby);
        if (moby_spark_nearby_hero(moby) != 0) {
            other_course = func_L00_005DE138();
            if (pvars->time_bonus != 0) {
                checkpoint_course_add_time(other_course, pvars->time_bonus);
            }
            checkpoint_course_record_pass(other_course, moby);
            func_00474368(moby, 5, -1);
        }
        moby_marker_add_forward(moby, 0x11, -1);
        callback_list_append_pal(&draw_callbacks, checkpoint_draw_glow, moby);
        break;
    case 5:
    case 6:
        checkpoint_bob(moby);
        pvars->fade -= 0.060000002f;
        if (pvars->fade <= 0.0f) {
            pvars->fade = 0.0f;
            func_00474368(moby, 8, -1);
        }
        moby->scale *= 1.1f;
        if (moby->state == 6) {
            moby->alpha = pvars->fade * 128.0f;
        } else {
            moby->alpha = pvars->fade * 255.0f;
        }
        callback_list_append_pal(&draw_callbacks, checkpoint_draw_glow, moby);
        break;
    case 7:
        checkpoint_bob(moby);
        if (first(moby)) {
            moby->alpha = 0x80;
            pvars->fade = 1.0f;
        }
        pvars->fade -= 0.060000002f;
        if (pvars->fade <= 0.0f) {
            pvars->fade = 0.0f;
            func_00474368(moby, 8, -1);
        }
        moby->scale *= 0.9f;
        moby->alpha = pvars->fade * 128.0f;
        callback_list_append_pal(&draw_callbacks, checkpoint_draw_glow, moby);
        break;
    case 8:
        if (pvars->next_index != -1) {
            follower = (Moby *)(moby_array + (pvars->next_index << 8));
            if (follower != 0 && follower->state != 0xFE && follower->state != 0xFD && follower->pvars != 0) {
                follower->pvars->previous_index = -1;
            }
        }
        moby_delete_pal(moby);
        return;
    }
    if ((u8)(moby->state - 3) < 2) {
        if (pvars->sound != -1) {
            if (sound_is_playing_on_moby_pal(moby, pvars->sound) == 0) {
                pvars->sound = -1;
            }
            if (pvars->sound != -1) {
                return;
            }
        }
        pvars->sound = sound_play_moby_pal(0, 4, moby);
    } else if (pvars->sound != -1) {
        sound_stop_handle(pvars->sound);
        pvars->sound = -1;
    }
}
