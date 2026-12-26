/* cflags: @ee29 -O2 -G16 */
/* Adapted from the PAL C in src/pal/overlays/shared/enemies/exploder_get_interface.c. */
#include "common.h"
#include "names/levels.h"

extern s32 D_L01_00222030;
extern s32 D_L01_00222038;
extern s32 D_L01_002225C8;
extern u8 D_L01_003AB120[28];
extern u8 D_L01_003AB140[28];
extern u8 D_L01_003A72F0[28];
extern u8 D_L01_00223DE0[16];
extern u8 D_L01_00223DF0[16];
extern u8 D_L01_00223B28[16];

#define TABLE_CASE(kind, table, size) \
    case kind:                       \
        *(size) = sizeof(table);     \
        return &(table);

/* Returns the address of the level's table for kind 13, 14 or 15 and writes its size in bytes;
   returns NULL for any other kind. */
void *flying_rider_get_interface_l05(void *moby, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(14, D_L01_003A72F0, size)
    TABLE_CASE(13, D_L01_002225C8, size)
    TABLE_CASE(15, D_L01_00223B28, size)
    default:
        return NULL;
    }
}

#undef TABLE_CASE
