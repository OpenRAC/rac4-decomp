#include "common.h"
#include "names/game.h"

void camera_update_view_matrix();                                 /* extern */

/* Updates the view matrix of view 1. */
void func_L00_00595E48(void) {
    camera_update_view_matrix(1);
}
