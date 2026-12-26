#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void ui_player_widgets_create();                                  /* extern */

/* Builds the current context's widgets through `ui_player_widgets_create`. */
void ui_player_widgets_create_level(void) {
    ui_player_widgets_create();
}
