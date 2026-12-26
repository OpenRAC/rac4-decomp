/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_L01_00220FC0;
extern u8 D_L01_003A4E30[28];
extern u8 D_L01_00223C28[16];
extern u8 object_data_block[16];

/* Returns a data block and its size for a query type: 13 and 14 give fixed blocks, 15 picks one
   by id 501 or 511. Returns null otherwise. */
void *crate_get_interface(s32 id, s32 block_type, s32 *size)
{
    switch (block_type) {
    case 14:
        *size = sizeof(D_L01_003A4E30);
        return &D_L01_003A4E30;
    case 15:
        if (id == 501) {
            *size = sizeof(D_L01_00223C28);
            return &D_L01_00223C28;
        }
        if (id == 511) {
            *size = sizeof(object_data_block);
            return &object_data_block;
        }
        return NULL;
    case 13:
        *size = sizeof(D_L01_00220FC0);
        return &D_L01_00220FC0;
    default:
        return NULL;
    }
}
