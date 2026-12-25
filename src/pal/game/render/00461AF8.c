#include "common.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 *indices;
    u8 pad10[0x20];
} PointLightLists;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
    u8 pad1C[4];
} Type2;

typedef struct {
    Type2 *start;
    Type2 *end;
} Type3;

extern PointLightLists point_light_slots[];
extern s32 *hero_count_ptr;
extern Type3 D_00221E48__pal;
extern Type2 *D_00221EA0[];
extern s32 func_004E5A70(s16 *, s16 *, s32);
extern s32 func_004DF6D8(s16 *, s16 *, s32);
extern s32 func_004E57E0(s16 *, s16 *, s32);

static inline void set16(u16 *d, u16 v) {
    *d = v;
}

/* Processes the three pending index ranges of point light slot `slot` and empties them. With
   more than one view, one halfword of each listed object in the first range is copied to the
   other views' arrays. */
void func_00461AF8(s32 slot) {
    PointLightLists *light = &point_light_slots[slot];
    s32 i;
    s32 j;
    s16 *index;
    Type2 *dst;

    if (light->indices != 0) {
        func_004E5A70(light->indices + light->f0, light->indices + light->f0 + light->f2, slot);
        if (*hero_count_ptr >= 2) {
            for (i = 1; i < *hero_count_ptr; i++) {
                dst = D_00221EA0[i];
                index = light->indices + light->f0;
                for (j = 0; j < light->f2; j++) {
                    set16(&dst[*index].f1A, D_00221E48__pal.start[*index].f1A);
                    index++;
                }
            }
        }
        light->f0 = 0;
        light->f2 = 0;
        func_004DF6D8(light->indices + light->f4, light->indices + light->f4 + light->f6, slot);
        light->f4 = 0;
        light->f6 = 0;
        func_004E57E0(light->indices + light->f8, light->indices + light->f8 + light->fA, slot);
        light->f8 = 0;
        light->fA = 0;
    }
}
