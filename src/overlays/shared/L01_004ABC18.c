/* cflags: @ee29 -O2 -G16 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/enemies/L01_004C45F0.c, with the US names. */
#include "common.h"

extern s32 D_L01_00222030;
extern s32 D_L01_00222038;
extern s32 D_L01_00221D88;
extern u8 D_L01_003AB120[28];
extern u8 D_L01_003AB140[28];
extern u8 D_L01_003AAD58[28];
extern u8 D_L01_00223DE0[16];
extern u8 D_L01_00223DF0[16];
extern u8 D_L01_00223CC8[16];

#define TABLE_CASE(kind, table, size) \
    case kind:                       \
        *(size) = sizeof(table);     \
        return &(table);

/* Returns the address of one of three 28-byte data blocks for `kind` 13, 14 or 15 and writes its
   size to `size`; returns NULL for other kinds. */
void *func_L01_004ABC18(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(14, D_L01_003AAD58, size)
    TABLE_CASE(13, D_L01_00221D88, size)
    TABLE_CASE(15, D_L01_00223CC8, size)
    default:
        return NULL;
    }
}

#undef TABLE_CASE
