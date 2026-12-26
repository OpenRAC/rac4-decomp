#include "pal/player_marker.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q pos;
    f32 f10;
    u32 color;
    s32 f18;
    f32 f1C;
    void *object;
    u8 hasPos;
    u8 f25;
    s16 f26;
    f32 f28;
    s32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
} Entry;

typedef struct {
    Entry entries[14];
    s32 count;
} EntryList;

extern s32 game_state;
s32 D_0021E578 = 0x40;
extern EntryList target_marker_list;

// Unless `game_state` is 2, appends an entry to the 14-slot table `target_marker_list`, alpha of the colour clamped to D_0021E578.
void target_marker_add(s32 a0, void *object, u32 color, const vu0_q *pos, s32 a4, s32 a5, s32 unused, f32 f10, f32 f1C, f32 f28, f32 f30, f32 f34, f32 f38, f32 f3C) {
    Entry *e;

    if (game_state != 2 && target_marker_list.count < 14) {
        e = &target_marker_list.entries[target_marker_list.count];
        e->object = object;
        e->f10 = f10;
        e->f18 = a4;
        e->f1C = f1C;
        e->f38 = f38;
        e->f3C = f3C;
        e->f25 = a0;
        e->color = color;
        if (D_0021E578 < (s32)(color >> 24)) {
            e->color = (color & 0xFFFFFF) | (D_0021E578 << 24);
        }
        e->f30 = f30;
        e->f34 = f34;
        if (pos != NULL) {
            e->pos = *pos;
            e->hasPos = 1;
        } else {
            e->hasPos = 0;
        }
        if (a5 == -1) {
            e->f2C = 2;
            e->f28 = 1.5707964f;
            e->f26 = 0;
        } else {
            e->f2C = a5;
            e->f28 = f28;
            e->f26 = 4;
        }
        target_marker_list.count++;
    }
}
