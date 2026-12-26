#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 tie_start;
    s16 tie_length;
    s16 shrub_start;
    s16 shrub_length;
    s16 tfrag_start;
    s16 tfrag_length;
    s16 *indices;
    u8 pad10[0x20];
} PointLightLists;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[4];
} TieInstance;

typedef struct {
    TieInstance *start;
    TieInstance *end;
} Type3;

extern PointLightLists point_light_slots[];
extern s32 *hero_count_ptr;
extern Type3 D_00221E48__pal;
extern TieInstance *D_00221EA0[];
extern s32 point_light_remove_from_ties(s16 *, s16 *, s32);
extern s32 point_light_remove_from_shrubs(s16 *, s16 *, s32);
extern s32 point_light_remove_from_tfrags(s16 *, s16 *, s32);

static inline void set16(u16 *d, u16 v) {
    *d = v;
}

/* Processes the three pending index ranges of point light slot `slot` and empties them. With
   more than one view, one halfword of each listed object in the first range is copied to the
   other views' arrays. */
void point_light_flush_lists(s32 slot) {
    PointLightLists *light = &point_light_slots[slot];
    s32 i;
    s32 j;
    s16 *index;
    TieInstance *dst;

    if (light->indices != 0) {
        point_light_remove_from_ties(light->indices + light->tie_start, light->indices + light->tie_start + light->tie_length, slot);
        if (*hero_count_ptr >= 2) {
            for (i = 1; i < *hero_count_ptr; i++) {
                dst = D_00221EA0[i];
                index = light->indices + light->tie_start;
                for (j = 0; j < light->tie_length; j++) {
                    set16(&dst[*index].f1A, D_00221E48__pal.start[*index].f1A);
                    index++;
                }
            }
        }
        light->tie_start = 0;
        light->tie_length = 0;
        point_light_remove_from_shrubs(light->indices + light->shrub_start, light->indices + light->shrub_start + light->shrub_length, slot);
        light->shrub_start = 0;
        light->shrub_length = 0;
        point_light_remove_from_tfrags(light->indices + light->tfrag_start, light->indices + light->tfrag_start + light->tfrag_length, slot);
        light->tfrag_start = 0;
        light->tfrag_length = 0;
    }
}
