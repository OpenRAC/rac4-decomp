#include "common.h"
#include "names/game.h"
#include "names/levels.h"

void camera_update_view_matrix();                                 /* extern */

/* Updates the view matrix of view 2. */
void split_screen_setup_view2(void) {
    camera_update_view_matrix(2);
}
