#include "common.h"
#include "names/game.h"

/* Returns the widget id that lies the given offset after the stored base id. */
s32 ui_id_offset(s32 *base, s32 offset) {
    return *base + offset;
}
