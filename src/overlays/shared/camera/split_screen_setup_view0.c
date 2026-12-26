#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void camera_update_view_matrix();                                 /* extern */

/* Updates the view matrix of view 0. */
void split_screen_setup_view0(void) {
    camera_update_view_matrix(0);
}
