#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 area_index;
    s32 spline_index;
    s32 area_list_index;
    u8 is_active;
} PathAreaVars;

typedef struct {
    u8 pad0[0xAC];
    PathAreaVars *fAC;
} Type2;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0xA];
    s32 *f1C;
    u8 pad20[0x10];
} Type4;

typedef struct {
    u8 pad0[0x20];
    Type4 f20[1];
} Type5;

typedef struct {
    u128 pos;
    f32 dist;
} Nearest;

extern Type5 *level_areas;
extern s32 *level_splines[];
extern s32 area_contains_point(u128 position, s32 index);
extern void keep_nearer_point(s32 *rec, u128 pos, u128 *best, f32 *dist);

/* Returns 0 when arg0->fAC->fC is 0 and 2 when `area_contains_point` accepts *arg1 for region f0. Otherwise starts a best point at *arg1 with distance 1048576.0f, runs `keep_nearer_point` on `level_splines`[f4] and on the `level_splines` record of every entry of `level_areas` list f8; when any ran, stores the best point to *arg1 and returns 2, else returns 1. */
s32 class_247c_get_nearest_path_point(Type2 *arg0, u128 *arg1)
{
    PathAreaVars *state = arg0->fAC;
    Type4 *list;
    Nearest best;
    s32 found;
    s32 i;

    if (state->is_active == 0) {
        return 0;
    }
    if (area_contains_point(*arg1, state->area_index) != 0) {
        return 2;
    }
    best.pos = *arg1;
    best.dist = 1048576.0f;
    found = 0;
    if (state->spline_index != -1) {
        keep_nearer_point(level_splines[state->spline_index], *arg1, &best.pos, &best.dist);
        found = 1;
    }
    if (state->area_list_index != -1) {
        list = &level_areas->f20[state->area_list_index];
        for (i = 0; i < list->f10; i++) {
            keep_nearer_point(level_splines[list->f1C[i]], *arg1, &best.pos, &best.dist);
            found = 1;
        }
    }
    if (found == 0) {
        return 1;
    }
    *arg1 = best.pos;
    return 2;
}
