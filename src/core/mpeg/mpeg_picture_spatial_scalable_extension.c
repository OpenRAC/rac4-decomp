/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void mpeg_error(void *, void *);
extern u8 str_picture_spatial_scalable_extension_is_not[];

/* Reports the decoder error message at `str_picture_spatial_scalable_extension_is_not`. */
void mpeg_picture_spatial_scalable_extension(void *arg0) {
    mpeg_error(arg0, str_picture_spatial_scalable_extension_is_not);
}
