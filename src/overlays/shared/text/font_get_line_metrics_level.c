#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void font_get_line_metrics();                                  /* extern */

/* Forwards to font_get_line_metrics. */
void font_get_line_metrics_level(void) {
    font_get_line_metrics();
}
