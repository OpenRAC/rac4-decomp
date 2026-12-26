#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} MapMark;

typedef struct {
    u8 pad0[0x14C];
    s32 flags;
    u8 pad150[0x20];
} Player;

typedef struct {
    u8 pad0[8];
    f32 time;
    s32 timer;
} State;

extern s32 game_state;
extern s32 *hero_count_ptr;
extern MapMark map_marks[64];
extern State map_state;
extern Player map_views[];

extern s32 timer_tick_short(s32 *);
extern s32 timer_tick_pal(s32 *);

// Once per frame (when `game_state` is 0): frees every one of the 64 slots of `map_marks` whose
// timer runs out (id -1), and when the timer of `map_state` runs out sets it back to 30 and sets
// bit 0x20 in the flags of each player of `map_views`. Then adds 1/50 s to the clock at +8.
void map_marks_update(void) {
    s32 i;

    if (game_state == 0) {
        for (i = 0; i < 64; i++) {
            if (map_marks[i].id != -1 && timer_tick_short(&map_marks[i].timer) != 0) {
                map_marks[i].id = -1;
                map_marks[i].unk14 = 0;
            }
        }
        if (timer_tick_pal(&map_state.timer) != 0) {
            map_state.timer = 30;
            for (i = 0; i < *hero_count_ptr; i++) {
                map_views[i].flags |= 0x20;
            }
        }
    }
    map_state.time += 0.020000001f;
}
