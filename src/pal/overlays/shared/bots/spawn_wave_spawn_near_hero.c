#include "pal/spawn_slot.h"
#include "pal/station_shape.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef long long s128;

typedef struct Hero {
    u8 pad0[0xA8];
    f32 fA8;
    u8 padAC[0x2EF0 - 0xAC];
    void *f2EF0;
} Hero;

extern Hero *local_hero_get_pal(s32);
extern s32 cell_list_pick_best_for_mobys(void *first, void *context, void *second, s128 *output, void *settings);
extern u8 D_003B74B8[];
extern u8 D_0024B080[];

/* Searches for a free place from the first hero's navigation data and the squad's map, spawns
   the wave entry there and adds the spot to the map at `tactical_paint_shape_short_pal`; returns 0 when that fails. */
u8 *spawn_wave_spawn_near_hero(SpawnSlot *actor, u8 *target, u8 *owner)
{
    vu0_q pos;
    u8 *result;

    if (actor == NULL || target == NULL || owner == NULL)
        return 0;
    if (actor->f0 <= 0 && actor->f4 == -1)
        return 0;
    if (!cell_list_pick_best_for_mobys(local_hero_get_pal(0)->f2EF0, owner + 0x2A0, local_hero_get_pal(0)->f2EF0, (s128 *)&pos, D_003B74B8))
        return 0;
    result = spawn_wave_create_moby_facing_player(pos, actor, target, owner);
    if (result == 0)
        return 0;
    func_L01_00573B80((Vec3Obj *)tactical_paint_shape_short, vec_x(pos), vec_y(pos), 1.0f);
    func_L01_00572B30(tactical_paint_shape_short, D_0024B080, local_hero_get_pal(0)->fA8, 0);
    return result;
}
