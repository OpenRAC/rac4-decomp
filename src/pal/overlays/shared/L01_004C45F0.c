/* cflags: @ee29 -O2 -G16 */
#include "common.h"

extern s32 D_L01_00222030;
extern s32 D_L01_00222038;
extern s32 D_L01_00222058;
extern u8 D_L01_003AB120[28];
extern u8 D_L01_003AB140[28];
extern u8 D_L01_003AB180[28];
extern u8 D_L01_00223DE0[16];
extern u8 D_L01_00223DF0[16];
extern u8 D_L01_00223E00[16];


#define TABLE_CASE(kind, table, size) \
    case kind:                       \
        *(size) = sizeof(table);     \
        return &(table);

void *func_L01_004C45F0(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(13, D_L01_00222030, size)
    TABLE_CASE(14, D_L01_003AB120, size)
    TABLE_CASE(15, D_L01_00223DE0, size)
    default:
        return NULL;
    }
}

void *func_L01_004C5D60(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(13, D_L01_00222038, size)
    TABLE_CASE(14, D_L01_003AB140, size)
    TABLE_CASE(15, D_L01_00223DF0, size)
    default:
        return NULL;
    }
}

void *func_L01_004C8610(void *arg0, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(14, D_L01_003AB180, size)
    TABLE_CASE(13, D_L01_00222058, size)
    TABLE_CASE(15, D_L01_00223E00, size)
    default:
        return NULL;
    }
}

#undef TABLE_CASE
