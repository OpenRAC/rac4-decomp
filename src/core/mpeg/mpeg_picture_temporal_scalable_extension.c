/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 mpeg_error(s32, u8 *);
extern u8 str_picture_temporal_scalable_extension_is_not[];

/* from rac3-decomp's func_001347D0 */
void mpeg_picture_temporal_scalable_extension(s32 a) {
    mpeg_error(a, str_picture_temporal_scalable_extension_is_not);
}
