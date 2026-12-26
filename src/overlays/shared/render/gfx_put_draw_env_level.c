#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void gfx_put_draw_env();                                  /* extern */

/* Appends the draw environment by calling gfx_put_draw_env. */
void gfx_put_draw_env_level(void) {
    gfx_put_draw_env();
}
