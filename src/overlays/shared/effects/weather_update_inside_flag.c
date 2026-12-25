/* cflags: -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *items;
    u8 pad24[0x30 - 0x24];
} Zone;

typedef struct {
    u8 pad0[0x20];
    Zone zones[1];
} ZoneTable;

typedef struct {
    u8 pad0[0x4E];
    u8 inside;
    u8 pad4F[0x58 - 0x4F];
    s32 exit_zone;
    s32 enter_zone;
    u8 pad60[4];
    f32 level;
} State;

typedef struct {
    u8 pad0[0xAC];
    State *state;
} Moby;

typedef struct {
    u8 data[0x470];
} Player;

Moby *D_00220B70 = 0;
extern Player cameras[];
extern ZoneTable *D_00222C18;
extern s32 func_00472518(Player *, s32, void *);

/* Sets the manager's inside flag and level to 1 when the player is in a cuboid of the enter
   zone, and clears both when in one of the exit zone. */
void weather_update_inside_flag(s32 player)
{
    u8 buf[0x10];
    State *state;
    Player *hero;
    Zone *zone;
    s32 i;

    if (D_00220B70 == 0) {
        return;
    }
    state = D_00220B70->state;
    hero = &cameras[player];
    if (state->enter_zone != -1) {
        zone = &D_00222C18->zones[state->enter_zone];
        for (i = 0; i < zone->count; i++) {
            if (func_00472518(hero, zone->items[i], buf)) {
                state->inside = 1;
                state->level = 1.0f;
                return;
            }
        }
    }
    if (state->exit_zone != -1) {
        zone = &D_00222C18->zones[state->exit_zone];
        for (i = 0; i < zone->count; i++) {
            if (func_00472518(hero, zone->items[i], buf)) {
                state->inside = 0;
                *(s32 *)&state->level = 0;
                return;
            }
        }
    }
}
