/* cflags: @ee29 -O2 -G16 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/enemies/exploder_get_interface.c, with the US names. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 D_L01_00222030;
extern s32 capture_point_progress_callbacks;
extern s32 hover_enemy_243f_message_interface;
extern u8 D_L01_003AB120[28];
extern u8 home_wanderer_vtable[28];
extern u8 hover_enemy_243f_interface[28];
extern u8 station_turret_assign_frame_l01[16];
extern u8 D_L01_00223DF0[16];
extern u8 hover_enemy_243f_interface_block[16];

#define TABLE_CASE(kind, table, size) \
    case kind:                       \
        *(size) = sizeof(table);     \
        return &(table);

/* Returns the address of one of three 28-byte data blocks for `kind` 13, 14 or 15 and writes its
   size to `size`; returns NULL for other kinds. */
void *hover_enemy_243f_get_interface(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(14, hover_enemy_243f_interface, size)
    TABLE_CASE(13, hover_enemy_243f_message_interface, size)
    TABLE_CASE(15, hover_enemy_243f_interface_block, size)
    default:
        return NULL;
    }
}

#undef TABLE_CASE
