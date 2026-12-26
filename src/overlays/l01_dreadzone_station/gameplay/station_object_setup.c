#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern u8 *hero_pointers[];
#define PAL_PLAYER_SLOT_COUNT 10

typedef struct {
    u8 active;
    u8 pad01[3];
    s32 transformIndex;
    u8 pad08[0x38];
    vu0_q saved[2];
} StationState;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 opacity;
    u8 pad31[0xAC - 0x31];
    StationState *data;
    u8 padB0[0xBE - 0xB0];
    u8 flags;
    u8 padBF[0xF0 - 0xBF];
    vu0_q rotation;
} StationObject;

extern s32 current_mission, current_level;
extern s32 current_zone_index[];
extern u8 D_0021EBF0, D_00220B60, D_00220B61;
extern u8 level_progress[];
extern u8 *level_cuboids;

extern void moby_set_state(StationObject *, s32, s32);
extern void hero_teleport(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void chunk_switch(s32, s32);

/* Progress rows hold 64 twelve-byte entries followed by a four-byte tail at +0x300. */
enum { ENTRY_SIZE = 12, ROW_FLAGS = 64 * ENTRY_SIZE, ROW_SIZE = ROW_FLAGS + 4 };

static inline u8 *currentEntry(void)
{
    return current_mission * ENTRY_SIZE + ((current_level - 1) % 20) * ROW_SIZE + level_progress;
}

/* Sets up a station object once: keeps its place, marks its row of the progress table as seen and picks its first state;
 * with the row's flag set it moves every player to its spot. */
s32 station_object_setup(StationObject *moby)
{
    StationState *vars;
    u8 *transform, *hero;
    s32 i, handled = 1;

    if (current_mission >= 8 && !D_0021EBF0)
        return 1;
    if (moby->state)
        return 0;

    vars = moby->data;
    moby->opacity = 255;
    {
        vu0_q *saved = vars->saved;
        saved[0] = moby->position;
        saved[1] = moby->rotation;
    }

    if (current_mission == 1 || current_mission == 6) {
        u8 *record = currentEntry();
        if (!record[9])
            record[9] = 1;
    }

    if (D_00220B60 && D_00220B61) {
        u8 *entry;
        moby_set_state(moby, 6, 1);
        entry = currentEntry();
        if (!entry[9])
            entry[9] = handled;
        return handled;
    } else if (vars->active) {
        moby_set_state(moby, 8, 0);
        if ((moby->flags ^ 1) & 1)
            moby->flags |= 1;
    } else if (D_00220B60 && !D_00220B61) {
        s32 flags = level_progress[((current_level - 1) % 20) * ROW_SIZE + ROW_FLAGS];
        if ((flags >> 4) & 1) {
            transform = level_cuboids + 0x80 * vars->transformIndex;
            /* The shared slot storage permits the final read-ahead.
             * Only slots 0 through 9 are processed. */
            for (i = 0, hero = hero_pointers[0]; i < PAL_PLAYER_SLOT_COUNT;
                 hero = hero_pointers[++i]) {
                if (hero)
                    hero_teleport(hero, transform + 0x30, transform + 0x70, -1, 1, 1, 0, 1);
            }
            chunk_switch(0, 0);
            if (current_zone_index[0])
                return 1;
            moby_set_state(moby, 12, 1);
        } else {
            moby_set_state(moby, 13, 1);
        }
    } else {
        moby_set_state(moby, 1, 1);
    }
    return 1;
}
