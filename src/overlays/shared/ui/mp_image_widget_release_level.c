#include "common.h"
#include "names/levels.h"

void mp_image_widget_release();                              /* extern */

/* Releases an image widget through `mp_image_widget_release`. */
void mp_image_widget_release_level(void) {
    mp_image_widget_release();
}
