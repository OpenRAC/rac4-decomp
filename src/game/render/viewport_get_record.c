#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 widescreen_enabled[];
extern u8 viewport_records[];
extern u8 viewport_widescreen_records[];

/* Returns the entry in the `viewport_widescreen_records` table for arg0 if the flag is set and the entry is non-null, else the `viewport_records` entry. */
void *viewport_get_record(s32 arg0) {
    void *var_v0;

    if ((widescreen_enabled[0] == 0) || (var_v0 = ((void **)viewport_widescreen_records)[arg0], (var_v0 == NULL))) {
        var_v0 = viewport_records + (arg0 * 0x28);
    }
    return var_v0;
}
