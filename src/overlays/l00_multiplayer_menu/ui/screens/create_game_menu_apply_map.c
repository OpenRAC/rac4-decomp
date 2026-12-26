/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/levels.h"

extern s32 mp_map_level_by_index(s32);
extern void create_game_menu_set_map_images(u8 *, s32);
extern s32 mp_map_index_by_level(s32);

#define VT(o, off) (*(u8 **)((o) + 0x58) + (off))
#define GET(off) (*(s32 (**)(u8 *))VT(*(u8 **)(arg0 + (off)), 0xA8))(*(u8 **)(arg0 + (off)))
#define SET(off, n) (*(s32 (**)(u8 *, s32))VT(*(u8 **)(arg0 + (off)), 0xA4))(*(u8 **)(arg0 + (off)), n)
#define SHOW(off, n) (*(s32 (**)(u8 *, s32, s32))VT(*(u8 **)(arg0 + (off)), 0x20))(*(u8 **)(arg0 + (off)), n, 0)

/* Applies the chosen map on the create game screen. For two particular maps it sets the option
   at 0xD0 to 0 and locks it; otherwise it restores that option from the value kept at 0x74C. */
void create_game_menu_apply_map(u8 *arg0) {
    s32 map;

    create_game_menu_set_map_images(arg0, mp_map_level_by_index(GET(0xC0)));
    map = GET(0xC0);
    if (map == mp_map_index_by_level(0x29) || (map = GET(0xC0), map == mp_map_index_by_level(0x30))) {
        SET(0xD0, 0);
        SHOW(0xD0, 3);
        SHOW(0x140, 3);
    } else {
        SHOW(0xD0, 0);
        SET(0xD0, arg0[0x74C] != 0);
        SHOW(0x140, arg0[0x74C] ? 0 : 3);
    }
}
