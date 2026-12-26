/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern s32 D_L01_00222030;
extern s32 home_wanderer_message_interface;
extern s32 drone_message_interface;
extern u8 D_L01_003AB120[28];
extern u8 home_wanderer_vtable[28];
extern u8 D_L01_003AB180[28];
extern u8 exploder_interface[16];
extern u8 home_wanderer_interface[16];
extern u8 drone_interface_block[16];


#define TABLE_CASE(kind, table, size) \
    case kind:                       \
        *(size) = sizeof(table);     \
        return &(table);

/* Returns one of three level data blocks by kind (13, 14 or 15) and stores its size; 0 for any
   other kind. */
void *exploder_get_interface(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(13, D_L01_00222030, size)
    TABLE_CASE(14, D_L01_003AB120, size)
    TABLE_CASE(15, exploder_interface, size)
    default:
        return NULL;
    }
}

/* Returns one of three level data blocks by kind (13, 14 or 15) and stores its size; 0 for any
   other kind. */
void *home_wanderer_get_interface(void *unused, s32 kind, s32 *size)
{
    switch (kind) {
    TABLE_CASE(13, home_wanderer_message_interface, size)
    TABLE_CASE(14, home_wanderer_vtable, size)
    TABLE_CASE(15, home_wanderer_interface, size)
    default:
        return NULL;
    }
}

/* Returns one of three data blocks by interface number (13, 14 or 15) and stores its size; NULL
   for any other number. */
void *drone_get_interface(void *moby, s32 interface_id, s32 *size)
{
    switch (interface_id) {
    TABLE_CASE(14, D_L01_003AB180, size)
    TABLE_CASE(13, drone_message_interface, size)
    TABLE_CASE(15, drone_interface_block, size)
    default:
        return NULL;
    }
}

#undef TABLE_CASE
