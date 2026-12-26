/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"
#define FIELD(base, type, offset) (*(type *)((u8 *)(base) + (offset)))
void *moby_spawn(s32, s32);
void moby_copy_placement(void *, s32);
void tip_marker_init(void *);
void tip_marker_flag_unlocked(void *);
extern s32 current_level;
extern s16 D_003BAB60[];

/* Creates a class 3950 moby for entry `number`, optionally with a second one for
   `second_number`, and sets both up. Entries from 26 on must lie in the current level's range.
   Returns the moby or 0. */
void *tip_marker_create(s32 number, u8 arg1, u8 arg2, u8 arg3, u8 arg4, s32 second_number) {
    s32 level_slot;
    void *moby;
    void *vars;
    void *second;
    if (number == -1)
        goto failed;
    level_slot = current_level % 20;
    if (number >= 26) {
        if (number < D_003BAB60[level_slot])
            return 0;
        if (number > D_003BAB60[level_slot + 1])
            return 0;
    }
    moby = moby_spawn(3950, 144);
    if (!moby) {
    failed:
        return 0;
    }
    vars = FIELD(moby, void *, 0xAC);
    moby_copy_placement(moby, 0);
    FIELD(vars, s32, 0x6C) = number;
    FIELD(vars, u8, 0x71) = arg1;
    FIELD(vars, u8, 0x72) = arg2;
    FIELD(vars, u8, 0x7C) = arg3;
    FIELD(vars, u8, 0x7D) = arg4;
    FIELD(vars, u8, 0x70) = 1;
    FIELD(vars, s32, 0x74) = -1;
    FIELD(vars, u8, 0x7F) = 0;
    FIELD(vars, u8, 0x7E) = 0;
    FIELD(vars, u8, 0x80) = 0;
    FIELD(vars, s8, 0x73) = -1;
    FIELD(vars, s32, 0x88) = -1;
    FIELD(vars, s32, 0x78) = -1;
    FIELD(vars, void *, 0x84) = 0;
    if (second_number != -1) {
        second = moby_spawn(3950, 144);
        FIELD(vars, void *, 0x84) = second;
        if (second) {
            vars = FIELD(second, void *, 0xAC);
            moby_copy_placement(second, 0);
            FIELD(vars, u8, 0x70) = 1;
            FIELD(vars, void *, 0x84) = 0;
            FIELD(vars, u8, 0x7F) = 0;
            FIELD(vars, u8, 0x7E) = 0;
            FIELD(vars, u8, 0x80) = 0;
            FIELD(vars, s32, 0x78) = FIELD(vars, s32, 0x88) = FIELD(vars, s8, 0x73) = -1;
            FIELD(vars, s32, 0x6C) = second_number;
        }
    }
    tip_marker_init(moby);
    tip_marker_flag_unlocked(moby);
    return moby;
}
