#include "common.h"

#include "vu0.h"
#include "names/levels.h"
extern u8 *func_006658C0(s32);
extern s32 func_L01_0056C7E8();
extern s32 func_L01_0056F250(void *first, void *context, void *second, void *output, void *settings);
extern s32 tactical_map_paint(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);
extern s32 tactical_shape_set_circle(void *o, f32 x, f32 y, f32 z);
extern u8 D_003B7478[];
extern u8 D_24AF80[];
extern u8 D_24B080[];

/* Searches for a free place from the first hero's navigation data and the squad's map, spawns
   the wave entry there and adds the spot to the map at D_24B080; returns 0 when that fails. */
s32 func_L01_0056C5A0(u8 *entry, s32 wave, s32 squad) {
    vu0_q position;
    s32 spawned;
    u8 *hero;

    if (entry == 0) {
        return 0;
    }
    if (wave == 0) {
        return 0;
    }
    if (squad == 0) {
        return 0;
    }
    if (*(s16 *)entry <= 0 && *(s32 *)(entry + 4) == -1) {
        return 0;
    }
    hero = func_006658C0(0);
    if (func_L01_0056F250((void *)*(s32 *)(hero + 0x2EF0), (void *)(squad + 0x2A0),
                          (void *)*(s32 *)(func_006658C0(0) + 0x2EF0), &position, D_003B7478) != 0) {
        spawned = func_L01_0056C7E8(position, entry, wave, squad);
        if (spawned != 0) {
            tactical_shape_set_circle(D_24B080, vec_x(position), vec_y(position), 1.0f);
            tactical_map_paint(D_24B080, D_24AF80, *(f32 *)(func_006658C0(0) + 0xA8), 0);
            return spawned;
        }
    }
    return 0;
}
