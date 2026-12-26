#include "common.h"
#include "pal/menu_labels.h"
#include "names/pal/levels.h"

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
