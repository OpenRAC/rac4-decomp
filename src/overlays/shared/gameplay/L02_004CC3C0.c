#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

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
extern s32 D_0022251C;
extern u8 *D_00222794;

extern void func_L02_004CC950(Moby *);
extern void func_L02_004CCA18(Moby *);
extern s32 func_L02_004CCAA0(Moby *);
extern void *func_L00_005DB7B8(void);
extern void func_L02_004CC318(void *, s32);
extern void func_L00_0061E508(Moby *, s32, s32);
extern void func_L02_004CC378(void *, Moby *);
extern void moby_set_state(Moby *, s32, s32);
extern void callback_list_append(void *, void (*)(), void *);
extern void func_L02_004CD498();
extern s32 func_L02_004CD420(s32);
extern void moby_delete(Moby *);
extern s32 sound_is_playing_on_moby(Moby *, s16);
extern s32 sound_play_moby(s32, s32, Moby *);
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
void func_L02_004CC3C0(Moby *moby)
{
    Vars *pvars;
    void *course;
    void *other_course;
    Moby *previous;
    Moby *next;
    Moby *follower;

    if (moby->state == 0) {
        func_L02_004CC950(moby);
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
        func_L02_004CCA18(moby);
        if (game_difficulty == 0 && func_L02_004CCAA0(moby) != 0) {
            course = func_L00_005DB7B8();
            if (pvars->time_bonus != 0) {
                func_L02_004CC318(course, pvars->time_bonus);
            }
            func_L00_0061E508(moby, 0x11, -1);
            func_L02_004CC378(course, moby);
            moby->alpha = 0x80;
            pvars->fade = 1.0f;
            moby_set_state(moby, 6, -1);
            callback_list_append(&D_0022251C, func_L02_004CD498, moby);
            if (pvars->previous_index == -1) {
                break;
            }
            previous = (Moby *)(D_00222794 + (pvars->previous_index << 8));
            if (previous == 0 || previous->state == 0xFE || previous->state == 0xFD || previous->state == 5 || previous->state == 6 ||
                previous->state == 7 || previous->state == 8) {
                break;
            }
            func_L02_004CC378(course, previous);
            moby_set_state(previous, 7, -1);
            break;
        }
    case 1:
        if (func_L02_004CD420(pvars->previous_index) == 0) {
            break;
        }
        moby_set_state(moby, 3, -1);
        if (pvars->next_index == -1) {
            break;
        }
        next = (Moby *)(D_00222794 + (pvars->next_index << 8));
        if (next == 0 || next->state == 0xFE || next->state == 0xFD) {
            break;
        }
        moby_set_state(next, 2, -1);
        break;
    case 3:
        if (first(moby)) {
            moby->x31 = 1;
            moby->flags &= 0xFFFE;
        }
        func_L02_004CCA18(moby);
        pvars->fade += 0.05f;
        if (1.0f <= pvars->fade) {
            pvars->fade = 1.0f;
            moby_set_state(moby, 4, -1);
        }
        moby->alpha = pvars->fade * 200.0f;
        if (func_L02_004CCAA0(moby) != 0) {
            other_course = func_L00_005DB7B8();
            if (pvars->time_bonus != 0) {
                func_L02_004CC318(other_course, pvars->time_bonus);
            }
            func_L02_004CC378(other_course, moby);
            moby_set_state(moby, 5, -1);
        }
        func_L00_0061E508(moby, 0x11, -1);
        callback_list_append(&D_0022251C, func_L02_004CD498, moby);
        break;
    case 4:
        func_L02_004CCA18(moby);
        if (func_L02_004CCAA0(moby) != 0) {
            other_course = func_L00_005DB7B8();
            if (pvars->time_bonus != 0) {
                func_L02_004CC318(other_course, pvars->time_bonus);
            }
            func_L02_004CC378(other_course, moby);
            moby_set_state(moby, 5, -1);
        }
        func_L00_0061E508(moby, 0x11, -1);
        callback_list_append(&D_0022251C, func_L02_004CD498, moby);
        break;
    case 5:
    case 6:
        func_L02_004CCA18(moby);
        pvars->fade -= 0.05f;
        if (pvars->fade <= 0.0f) {
            pvars->fade = 0.0f;
            moby_set_state(moby, 8, -1);
        }
        moby->scale *= 1.1f;
        if (moby->state == 6) {
            moby->alpha = pvars->fade * 128.0f;
        } else {
            moby->alpha = pvars->fade * 255.0f;
        }
        callback_list_append(&D_0022251C, func_L02_004CD498, moby);
        break;
    case 7:
        func_L02_004CCA18(moby);
        if (first(moby)) {
            moby->alpha = 0x80;
            pvars->fade = 1.0f;
        }
        pvars->fade -= 0.05f;
        if (pvars->fade <= 0.0f) {
            pvars->fade = 0.0f;
            moby_set_state(moby, 8, -1);
        }
        moby->scale *= 0.9f;
        moby->alpha = pvars->fade * 128.0f;
        callback_list_append(&D_0022251C, func_L02_004CD498, moby);
        break;
    case 8:
        if (pvars->next_index != -1) {
            follower = (Moby *)(D_00222794 + (pvars->next_index << 8));
            if (follower != 0 && follower->state != 0xFE && follower->state != 0xFD && follower->pvars != 0) {
                follower->pvars->previous_index = -1;
            }
        }
        moby_delete(moby);
        return;
    }
    if ((u8)(moby->state - 3) < 2) {
        if (pvars->sound != -1) {
            if (sound_is_playing_on_moby(moby, pvars->sound) == 0) {
                pvars->sound = -1;
            }
            if (pvars->sound != -1) {
                return;
            }
        }
        pvars->sound = sound_play_moby(0, 4, moby);
    } else if (pvars->sound != -1) {
        sound_stop_handle(pvars->sound);
        pvars->sound = -1;
    }
}
