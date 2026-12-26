#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
typedef u128 Quadword;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
extern Quadword turret_get_aim_position(const u8 *object);
extern Vec turret_get_aim_rotation(void *arg0);
extern s32 turret_get_attack_params(void *arg0);
extern s32 cell_list_pick_best(u128 a0, s32 a1, Quadword a2, void *a3, void *a4, s32 a5);
extern s32 target_find_closest_in_list(u128 a0);

/* When a record is linked at pvars +0x410, runs `cell_list_pick_best` with the aim position,
   rotation and attack parameters to fill pvars +0x5A0, stores `target_find_closest_in_list` of that at
   +0x5F4 and returns 1; otherwise returns 0. */
s32 bot_pick_attack_spot(u8 *moby, u128 start)
{
    u8 *pvars = *(u8 **)(moby + 0xAC);
    s32 record = *(s32 *)(pvars + 0x410);
    s32 key;
    u8 *result;
    Quadword aim_position;
    Vec rotation;
    s32 params;

    if (record != 0) {
        key = record + 0x2A0;
        aim_position = turret_get_aim_position(moby);
        result = pvars + 0x5A0;
        rotation = turret_get_aim_rotation(moby);
        params = turret_get_attack_params(moby);
        if (cell_list_pick_best(start, key, aim_position, &rotation, result, params) != 0) {
            *(s32 *)(pvars + 0x5F4) = target_find_closest_in_list(*(u128 *)(pvars + 0x5A0));
            return 1;
        }
    }
    return 0;
}
