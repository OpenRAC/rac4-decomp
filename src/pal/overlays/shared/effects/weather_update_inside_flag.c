#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x4E];
    u8 inside;
    u8 pad4F[0x58 - 0x4F];
    s32 exit_zone;
    s32 enter_zone;
    u8 pad60[0x64 - 0x60];
    f32 level;
} State;

typedef struct {
    u8 pad0[0xAC];
    State *unkAC;
} Type2;

typedef struct {
    u8 pad0[0x12];
    s16 unk12;
    u8 pad14[0x20 - 0x14];
    s32 *unk20;
} Type3;

extern s32 cuboid_contains_point_ntsc(s32, s32, void *);
extern u8 cameras[];
extern u8 *level_areas;
/* Strong definition in L01_003CEE88.c, as in L01_003CE290.c. */
Type2 *weather_controller_moby __attribute__((weak)) = 0;

/* Tests slot index against the shapes of the two regions linked to the current object; sets or clears its flag. */
void weather_update_inside_flag(s32 index)
{
    State *link;
    u8 *entry;
    Type3 *region;
    s32 i;
    Quadword out;

    if (weather_controller_moby == 0)
        return;
    link = weather_controller_moby->unkAC;
    entry = cameras + index * 0x470;
    if (link->enter_zone != -1) {
        region = (Type3 *)(level_areas + (link->enter_zone * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (cuboid_contains_point_ntsc((s32)entry, region->unk20[i], &out)) {
                link->inside = 1;
                link->level = 1.0f;
                return;
            }
        }
    }
    if (link->exit_zone != -1) {
        region = (Type3 *)(level_areas + (link->exit_zone * 0x30 + 0x20));
        for (i = 0; i < region->unk12; i++) {
            if (cuboid_contains_point_ntsc((s32)entry, region->unk20[i], &out)) {
                link->inside = 0;
                link->level = 0.0f;
                return;
            }
        }
    }
}
