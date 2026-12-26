/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/ui/screens/mp_map_index_by_level.c, with the US names. */
#include "common.h"
#include "pal/menu_labels.h"
#include "names/levels.h"

/* Convert a menu identifier into its label-table index. */
s32 mp_map_index_by_level(s32 identifier)
{
    switch (identifier) {
#define RETURN_INDEX(identifier, index) case identifier: return index;
        PAL_MENU_LABELS(RETURN_INDEX)
#undef RETURN_INDEX
    default:
        return -1;
    }
}
