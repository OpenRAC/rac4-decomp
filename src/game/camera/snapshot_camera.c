#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void mem_copy_quadword_pairs(void *, void *, s32);
typedef struct { u8 pad0[0x50]; void *camera_object; u8 pad54[0x470 - 0x54]; } Camera;
extern Camera cameras[];
extern u8 camera_behavior_snapshots[];
extern u8 D_00233F10[];
extern void mem_copy_quadword_pairs();

/* from rac3-decomp's func_00382A80 */
void snapshot_camera(s32 player) {
    s32 temp_s1;
    void *temp_s0;
    void *temp_s2;
    temp_s2 = (player * 0xB0) + camera_behavior_snapshots;
    { Camera *p = &cameras[player]; mem_copy_quadword_pairs(temp_s2, p->camera_object, 0xB0); }
    temp_s1 = player * 0x780;
    temp_s0 = temp_s1 + D_00233F10;
    mem_copy_quadword_pairs(temp_s0, temp_s1 + (D_00233F10 - 0x500), 0x280);
    (*(void **)((u8 *)(temp_s2) + 0x70)) = temp_s0;
}
