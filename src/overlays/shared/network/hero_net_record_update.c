#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern s32 camera_invert_pitch[];
extern s32 camera_invert_yaw[];
extern s32 camera_turn_speed_setting[];
extern s32 online_session_state[];
typedef struct { char pad[0x4c]; s32 time; s32 data[12]; } Obj;
typedef struct { char pad[4]; Obj *obj; } Link;
typedef struct { char pad[0x2f10]; s32 index; char pad2[0x14]; Link *link; } Arg;
/* Copies the player's three values from each of three global tables into the hero's network
   record, and refreshes the record's time when it is more than 1200 behind the network time. */
void hero_net_record_update(Arg *hero) {
    s32 player = hero->index;
    Obj *obj = hero->link->obj;
    s32 *a = &camera_invert_pitch[player];
    s32 *b = &camera_invert_yaw[player];
    s32 *c = &camera_turn_speed_setting[player];
    s32 *out = &obj->data[8];
    s32 i = 2;
    do {
        *(s32 *)((char *)out - 24) = *a; a += 10;
        *(s32 *)((char *)out - 12) = *b; b += 10;
        out[0] = *c; c += 10;
        out++;
    } while (--i >= 0);
    if (obj->time < online_session_state[0x218/4] - 0x4b0)
        obj->time = online_session_state[0x218/4];
}
