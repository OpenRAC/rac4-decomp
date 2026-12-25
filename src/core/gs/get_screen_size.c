/* cflags: -G0 */
#include "common.h"
#include "names/core.h"

/* Returns the screen size 640 by 448 through width and height; the first argument is unused. */
void get_screen_size(s32 unused, f32 *width, f32 *height) {
    *width = 640.0f;
    *height = 448.0f;
}
