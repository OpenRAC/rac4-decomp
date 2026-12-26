#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"
extern u8 *func_006658C0(s32);
extern s32 spawn_wave_create_moby_facing_player();
extern s32 cell_list_pick_best_for_mobys(void *first, void *context, void *second, void *output, void *settings);
extern s32 tactical_map_paint(u8 *arg0, u8 *arg1, f32 arg3, s32 arg2);
extern s32 tactical_shape_set_circle(void *o, f32 x, f32 y, f32 z);
extern u8 D_003B7478[];
extern u8 D_24AF80[];
extern u8 tactical_paint_shape_short[];

/* Searches for a free place from the first hero's navigation data and the squad's map, spawns
   the wave entry there and adds the spot to the map at `tactical_paint_shape_short`; returns 0 when that fails. */
s32 spawn_wave_spawn_near_hero(u8 *entry, s32 wave, s32 squad) {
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
    if (cell_list_pick_best_for_mobys((void *)*(s32 *)(hero + 0x2EF0), (void *)(squad + 0x2A0),
                          (void *)*(s32 *)(func_006658C0(0) + 0x2EF0), &position, D_003B7478) != 0) {
        spawned = spawn_wave_create_moby_facing_player(position, entry, wave, squad);
        if (spawned != 0) {
            tactical_shape_set_circle(tactical_paint_shape_short, vec_x(position), vec_y(position), 1.0f);
            tactical_map_paint(tactical_paint_shape_short, D_24AF80, *(f32 *)(func_006658C0(0) + 0xA8), 0);
            return spawned;
        }
    }
    return 0;
}
