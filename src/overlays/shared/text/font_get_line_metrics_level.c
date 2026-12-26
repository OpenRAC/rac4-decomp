#include "common.h"
#include "names/game.h"
#include "names/levels.h"

s32 font_get_line_metrics();                                  /* extern */

/* Forwards to font_get_line_metrics. */
s32 font_get_line_metrics_level(void) {
    return font_get_line_metrics();
}
